#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x14026b170
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14026b180 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14026b180

// @f4 0x14026b1c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14026b1d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14026b1d0

// @f4 0x14026b770
// NVFlex::Simulation::~Simulation   simulation.cpp:161
namespace f4m_14026b780 {
struct FlexSolver;
struct FlexContainer;
extern "C" void flexFree(void *);
extern "C" void flexExtDestroyContainer(FlexContainer *);
extern "C" void flexDestroySolver(FlexSolver *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  void destroy() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct FlexStorage {
  void *data;
  unsigned capacity;
  void NVFlex_PinnedArrayAllocator_Deallocate();
};
struct FlexArray : FlexStorage, BSTArrayBase {
  void destroy() {
    if (data) {
      NVFlex_PinnedArrayAllocator_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct RefObject {
  virtual ~RefObject();
  virtual void DeleteThis();
  long references;
  unsigned release() {
    unsigned remaining = _InterlockedDecrement(&references);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
struct GeometryCache {
  char storage[0x1b8];
  void NVFlex_CollisionGeometryCache_dtor();
};
struct ParticleState {
  char state[0x50];
  void BSTArray_dtor();
};
struct FlexSimulation {
  ~FlexSimulation();
  FlexSolver *solver;
  FlexContainer *container;
  char solverSettings[0x188];
  HeapArray particles, instances, assets;
  FlexArray rigidOffsets, rigidIndices, rigidCoefficients, rigidPositions,
      rigidNormals, rotations, translations;
  HeapArray shapes, shapeIndices, shapeMaterials, shapeFlags;
  unsigned long long shapeState;
  HeapArray constraints;
  FlexArray constraintsBuffer;
  ParticleState particleState;
  RefObject *scene;
  char simulationState[0x208];
  GeometryCache collisionGeometry;
  void *lowerBound, *upperBound;
};
// src: paired solver and container construction and release
FlexSimulation::~FlexSimulation() {
  flexFree(lowerBound);
  flexFree(upperBound);
  if (container) {
    flexExtDestroyContainer(container);
    container = 0;
  }
  if (solver) {
    flexDestroySolver(solver);
    solver = 0;
  }
  collisionGeometry.NVFlex_CollisionGeometryCache_dtor();
  RefObject *object = scene;
  if (object)
    object->release();
  particleState.BSTArray_dtor();
  constraintsBuffer.destroy();
  constraints.destroy();
  shapeFlags.destroy();
  shapeMaterials.destroy();
  shapeIndices.destroy();
  shapes.destroy();
  translations.destroy();
  rotations.destroy();
  rigidNormals.destroy();
  rigidPositions.destroy();
  rigidCoefficients.destroy();
  rigidIndices.destroy();
  rigidOffsets.destroy();
  assets.destroy();
  instances.destroy();
  particles.destroy();
}
}   // namespace f4m_14026b780

// @f4 0x14026bae0
// NVFlex::Simulation::beginAddDebris   simulation.cpp:178
namespace f4m_14026baf0 {
// NVFlex_Simulation_beginAddDebris: passes the call on to the object held at +0x370.
// src: reasoned (name unknown)
struct Inner_14026baf0 {
    uint64_t unk00;  // 00

    void NVFlex_DebrisRenderer_BeginUpdateDebris();
};

struct Object_14026baf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    Inner_14026baf0* inner;  // 370

    void NVFlex_Simulation_beginAddDebris();
};

void Object_14026baf0::NVFlex_Simulation_beginAddDebris()
{
    inner->NVFlex_DebrisRenderer_BeginUpdateDebris();
}
}   // namespace f4m_14026baf0

// @f4 0x14026c030
// NVFlex::Simulation::endAddDebris   simulation.cpp:242
namespace f4m_14026c040 {
// NVFlex_Simulation_endAddDebris: passes the call on to the object held at +0x370.
// src: reasoned (name unknown)
struct Inner_14026c040 {
    uint64_t unk00;  // 00

    void NVFlex_DebrisRenderer_EndUpdateDebris();
};

struct Object_14026c040 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    Inner_14026c040* inner;  // 370

    void NVFlex_Simulation_endAddDebris();
};

void Object_14026c040::NVFlex_Simulation_endAddDebris()
{
    inner->NVFlex_DebrisRenderer_EndUpdateDebris();
}
}   // namespace f4m_14026c040

// @f4 0x14026c2a0
// NVFlex::Simulation::computeBounds   simulation.cpp:267
namespace f4m_14026c2b0 {
extern float fBS2HkScaleSC_f;

struct Object2_14026c2b0 {
    float x; 
    float y; 
    float z; 
};

__declspec(align(16)) struct Point4_14026c2b0 {
    float x; 
    float y; 
    float z; 
    float w; 
};

__declspec(align(16)) struct Point4Pair_14026c2b0 {
    Point4_14026c2b0 first; 
    Point4_14026c2b0 second; 
};

struct Object_14026c2b0 {
    uint8_t unk00[0x738]; 
    Object2_14026c2b0* unk738; 
    Object2_14026c2b0* unk740; 
};

void NVFlex_Simulation_computeBounds(Object_14026c2b0* object, Point4Pair_14026c2b0* result)
{
    float scale = fBS2HkScaleSC_f;

    Object2_14026c2b0* first = object->unk738;
    Point4Pair_14026c2b0 computed;
    computed.first.x = scale * first->x;
    computed.first.y = scale * first->y;
    computed.first.z = scale * first->z;
    computed.first.w = 0.0f;

    Object2_14026c2b0* second = object->unk740;
    computed.second.x = scale * second->x;
    computed.second.y = scale * second->y;
    computed.second.z = scale * second->z;
    computed.second.w = 0.0f;

    *result = computed;
}
}   // namespace f4m_14026c2b0

// @f4 0x14026c700
// NVFlex::Simulation::finalize   simulation.cpp:658
namespace f4m_14026c710 {
void NVFlex_Simulation_updateInstances();

void NVFlex_Simulation_finalize(void)
{
    NVFlex_Simulation_updateInstances();
    return;
}
}   // namespace f4m_14026c710

// @f4 0x14026d0d0
// NVFlex::Simulation::updateForceFields   simulation.cpp:478
namespace f4m_14026d0e0 {
// BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c67f28[];
extern const void* DAT_142c496c8[];

namespace NVFlex {

// The block of a pinned array.  src: PC_PDB_2019 NVFlex::PinnedArrayAllocator
class PinnedArrayAllocator {
public:
    void* pBuffer;
    uint32_t uiAllocSize;
};

}

// A BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>, its vtable set by hand.
struct Unknown14026d0e0Functor {
    const void* const* vtable;
    NVFlex::PinnedArrayAllocator* allocator;
};

// How a force field pushes.  src: PC_PDB_2019 FlexForceExtMode
enum FlexForceExtMode {
    eFlexExtModeForce = 0,
    eFlexExtModeImpulse = 1,
    eFlexExtModeVelocityChange = 2
};

// A force field as the solver takes it.  src: PC_PDB_2019 FlexExtForceField
struct FlexExtForceField {
    float mPosition[3];
    float mRadius;
    float mStrengthMin;
    float mStrengthMax;
    float mBias[3];
    FlexForceExtMode mMode;
    bool mLinearFalloff;
};

// The engine's dynamic array of trivial items.  src: PC_PDB_2019 (BSTArray layout)
template <class T, class Allocator>
class Unknown14026d0e0Array {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.pBuffer)[index]; }

    void Clear()
    {
        if (allocator.pBuffer) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.pBuffer, index, index + 1, base.size - index - 1, sizeof(T));
            --base.size;
        }
    }

    void Add(const T& item)
    {
        Unknown14026d0e0Functor functor;
        functor.vtable = DAT_142c67f28;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.pBuffer) + index) T(item);
        }
    }

    Allocator allocator;
    BSTArrayBase base;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown14026d0e0HeapArray {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(T));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace NVFlex {

// src: PC_PDB_2019 NVFlex::Simulation
class Simulation {
public:
    // A push from an explosion that fades over its lifetime.  src: PC_PDB_2019 NVFlex::Simulation::Explosion
    struct Explosion {
        float age;
        float lifetime;
        NiPoint3 position;
        float radius;
        float strengthMin;
        float strengthMax;
        float bias;
    };

private:
    void updateForceFields(float dt);

public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    Unknown14026d0e0HeapArray<Explosion> explosions;
    Unknown14026d0e0Array<FlexExtForceField, PinnedArrayAllocator> forceFields;
};

// Turns the live explosions into force fields and ages them, dropping those past their lifetime.
// src: PC_PDB_2019 0x14026d0e0
void Simulation::updateForceFields(float dt)
{
    forceFields.Clear();
    for (uint32_t i = 0; i < explosions.base.size;) {
        const Explosion& explosion = explosions[i];
        FlexExtForceField field;
        field.mPosition[0] = explosion.position.x;
        field.mPosition[1] = explosion.position.y;
        field.mPosition[2] = explosion.position.z;
        field.mRadius = explosion.radius;
        field.mBias[0] = 0.0f;
        field.mBias[1] = 0.0f;
        field.mBias[2] = explosion.bias;
        field.mStrengthMin = explosion.strengthMin;
        field.mStrengthMax = explosion.strengthMax;
        field.mLinearFalloff = true;
        field.mMode = eFlexExtModeImpulse;
        forceFields.Add(field);
        explosions[i].age += dt;
        if (!(explosions[i].lifetime >= explosions[i].age)) {
            explosions.RemoveAt(i);
        } else {
            ++i;
        }
    }
}

}
}   // namespace f4m_14026d0e0

// @f4 0x14026df30
// NVFlex::Simulation::tick   simulation.cpp:600
namespace f4m_14026df40 {
struct Simulation;
struct GlobalData;
struct GlobalData
{
    uint8_t pad0[0x700];
    float m700;
    float m704;
    float m708;
};

struct Simulation
{
    void* m0;
    void* m8;
    uint8_t pad10[0x184];
    float m194;
    uint8_t pad198[0x48];
    void* m1e0;
    uint8_t pad1e8[0x10];
    void* m1f8;
    uint8_t pad200[0x10];
    void* m210;
    uint8_t pad218[0x8];
    int m220;
    uint8_t pad224[0x4];
    void* m228;
    uint8_t pad230[0x28];
    void* m258;
    uint8_t pad260[0x10];
    void* m270;
    uint8_t pad278[0x90];
    void* m308;
    uint8_t pad310[0x8];
    int m318;
    uint8_t pad31c[0x14];
    int m330;
    uint8_t pad334[0xc];
    void* m340;
    void* m348;
    void* m350;
    void* m358;
    int m360;
    uint8_t pad364[0x21c];
    unsigned char m580;
    uint8_t pad581[0x1b7];
    NiPoint3* simLower;
    NiPoint3* simUpper;
};

extern void* pPlayer;
extern float NVFlex_maxSpeed;
void NVFlex_CollisionGeometryCache_TrimTriangleMeshes(void*);
void NVFlex_Timer_ctor(void*, const char*);
void NVFlex_Timer_dtor(void*);
extern "C" {
void flexSetParticles(void*, void*, int, int);
void flexSetVelocities(void*, void*, int, int);
void flexSetPhases(void*, void*, int, int);
void flexSetActive(void*, void*, int, int);
void flexSetRigids(void*, void*, void*, void*, void*, void*, void*, void*, int, int);
void flexExtSetForceFields(void*, void*, int, int);
void flexUpdateSolver(void*, float, int, int);
void flexGetParticles(void*, void*, int, int);
void flexGetVelocities(void*, void*, int, int);
void flexGetBounds(void*, void*, void*, int);
void flexGetRigidTransforms(void*, void*, void*, int);
void flexSetFence();
void flexWaitFence();
}

void NVFlex_Simulation_tick(Simulation* apThis, float dt)
{
    unsigned char t[24];
    unsigned char t2[24];
    NVFlex_Timer_ctor(t, "tick");
    flexSetParticles(apThis->m0, apThis->m340, apThis->m360, 2);
    flexSetVelocities(apThis->m0, apThis->m350, apThis->m360, 2);
    flexSetPhases(apThis->m0, apThis->m348, apThis->m360, 2);
    flexSetActive(apThis->m0, apThis->m358, apThis->m360, 2);
    if (apThis->m220) {
        flexSetRigids(apThis->m0, apThis->m1e0, apThis->m1f8, apThis->m228, nullptr, apThis->m210, apThis->m258, apThis->m270, apThis->m220, 2);
    } else {
        flexSetRigids(apThis->m0, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0, 2);
    }
    if (apThis->m318) {
        flexExtSetForceFields(apThis->m8, apThis->m308, apThis->m318, 2);
    } else {
        flexExtSetForceFields(apThis->m8, nullptr, 0, 2);
    }
    flexUpdateSolver(apThis->m0, dt, 2, 0);
    flexGetParticles(apThis->m0, apThis->m340, apThis->m360, 2);
    flexGetVelocities(apThis->m0, apThis->m350, apThis->m360, 2);
    flexGetBounds(apThis->m0, apThis->simLower, apThis->simUpper, 2);
    if (apThis->m330) {
        flexGetRigidTransforms(apThis->m0, apThis->m258, apThis->m270, 2);
    }
    NVFlex_Timer_ctor(t2, "waitTime");
    flexSetFence();
    flexWaitFence();
    NVFlex_CollisionGeometryCache_TrimTriangleMeshes(&apThis->m580);
    NVFlex_Timer_dtor(t2);
    if (apThis->m360 == 0) {
        GlobalData* g = (GlobalData*)pPlayer;
        NiPoint3* u = apThis->simUpper;
        u->x = g->m700;
        u->y = g->m704;
        u->z = g->m708;
        NiPoint3* l = apThis->simLower;
        l->x = u->x;
        l->y = u->y;
        l->z = u->z;
    }
    NiPoint3* l = apThis->simLower;
    float margin = NVFlex_maxSpeed * apThis->m194;
    l->x -= margin;
    l->y -= margin;
    l->z -= margin;
    NiPoint3* u = apThis->simUpper;
    u->x = margin + u->x;
    u->y = margin + u->y;
    u->z = margin + u->z;
    NVFlex_Timer_dtor(t);
}
}   // namespace f4m_14026df40

// @f4 0x14026e210
// <lambda_18722f282d2bff3673c538a6ef87e746>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14026e220 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_18722f28_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14026e220

// @f4 0x14026e290
// <lambda_3b62c54df776481d463aea353725afdf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14026e2a0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3b62c54d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14026e2a0

// @f4 0x14026e320
// <lambda_5fd29bf4a737d7d01144ce983b146409>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14026e330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5fd29bf4_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14026e330

// @f4 0x14026e370
// <lambda_5fd29bf4a737d7d01144ce983b146409>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14026e380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5fd29bf4(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14026e380

// @f4 0x14026e3f0
// <lambda_b50b026b9462bf9bbc0800d24d9ce2f7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14026e400 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b50b026b_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14026e400

// @f4 0x14026e410
// <lambda_b50b026b9462bf9bbc0800d24d9ce2f7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14026e420 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b50b026b(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14026e420

// @f4 0x14026e480
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::ConstructItems<NVFlex::Simulation::Explosion const &>   bstarray.inl:1352
namespace f4m_14026e490 {
// src: PC_PDB_2019 0x14026e490
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::ConstructItems<NVFlex::Simulation::Explosion const&>
// (Shared/NVFlex/Simulation.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

namespace NVFlex {
namespace Simulation {
struct Explosion {
    float age;
    float lifetime;
    NiPoint3 position;
    float radius;
    float strengthMin;
    float strengthMax;
    float bias;
};
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::Simulation::Explosion&>(unsigned int, unsigned int, const NVFlex::Simulation::Explosion&);
}   // namespace f4m_14026e490

// @f4 0x14026e6c0
// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::ConstructItems<NVFlex::Simulation::Instance const &>   bstarray.inl:1352
namespace f4m_14026e6d0 {
// BSTArray_ConstructItems: placement-copy loop of the NVFlex::Simulation::Instance array (heap allocator)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct NiAVObject {
    void* vtbl;
    unsigned int uiRefCount;
};

struct NiAVObjectPtr {
    NiAVObject* m_pObject;
    NiAVObjectPtr(const NiAVObjectPtr& o) : m_pObject(o.m_pObject)
    {
        NiAVObject* p = o.m_pObject;
        if (p)
            _InterlockedIncrement((long*)&p->uiRefCount);
        m_pObject = p;
    }
};

namespace NVFlex {
struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    Quaternion(const Quaternion& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
struct DebrisTemplate;
namespace Simulation {
struct Instance {
    Quaternion rotation;
    NiPoint3 translation;
    int group;
    int particleOffset;
    int sleepCounter;
    float lifetime;
    NiAVObjectPtr node;
    DebrisTemplate* debris;
};
}
}

class InstanceArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, const NVFlex::Simulation::Instance& aP0);
};

void InstanceArray::BSTArray_ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, const NVFlex::Simulation::Instance& aP0)
{
    NVFlex::Simulation::Instance* p = static_cast<NVFlex::Simulation::Instance*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) NVFlex::Simulation::Instance(aP0);
        ++p;
    }
}
}   // namespace f4m_14026e6d0

// @f4 0x14026e760
// BSTArray<hknpBodyId,BSTArrayHeapAllocator>::ConstructItems<hknpBodyId const &>   bstarray.inl:1352
namespace f4m_14026e770 {
struct ValueArray
{
    uint32_t* elements;
};

void BSTArray_ConstructItems_2(ValueArray* object, uint32_t index, uint32_t count, const uint32_t& value)
{
    uint32_t* entry = object->elements + index;
    if (count == 0)
        return;
    uint64_t remaining = count;
    do
    {
        if (entry != NULL)
            *entry = value;
        ++entry;
    } while (--remaining != 0);
}
}   // namespace f4m_14026e770

// @f4 0x14026e790
// hkIntVector::load<4>   hksseintvector.inl:343
namespace f4m_14026e7a0 {
// A 32-byte block whose first 16 bytes form an aligned 128-bit field.
struct Unk32 {
    __m128i unk00;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};

// Copies the first 16-byte aligned block from src to dst.
void hkIntVector_load(Unk32* dst, const Unk32* src) {
    dst->unk00 = src->unk00;
}
}   // namespace f4m_14026e7a0

// @f4 0x14026e7a0
// hkIntVector::store<2>   hksseintvector.inl:477
namespace f4m_14026e7b0 {
// src: reasoned - stores the first component of a packed double vector.
void StoreFirstDouble(const __m128d* value, double* output)
{
    __m128d components = *value;
    _mm_store_sd(output, components);
}
}   // namespace f4m_14026e7b0

// @f4 0x14026e7b0
// hkIntVector::store<4>   hksseintvector.inl:477
namespace f4m_14026e7c0 {
// Copies the 16-byte-aligned 128-bit value pointed to by the first argument onto the second.
void hkIntVector_store(const __m128i* src, __m128i* dst)
{
    *dst = *src;
}
}   // namespace f4m_14026e7c0

// @f4 0x14026e7c0
// BSTArray<int,BSTArrayHeapAllocator>::BSTArray<int,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14026e7d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14026e7d0

// @f4 0x14026e7e0
// BSTArray<int,NVFlex::PinnedArrayAllocator>::BSTArray<int,NVFlex::PinnedArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026e7f0 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_ctor_2(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 4);
    return storage;
}
}   // namespace f4m_14026e7f0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026e850
// BSTArray<int,NVFlex::PinnedArrayAllocator>::BSTArray<int,NVFlex::PinnedArrayAllocator>   bstarray.inl:43
namespace f4m_14026e860 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_3(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14026e860

// @f4 0x14026e880
// BSTArray<float,NVFlex::PinnedArrayAllocator>::BSTArray<float,NVFlex::PinnedArrayAllocator>   bstarray.inl:43
namespace f4m_14026e890 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_4(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14026e890

// @f4 0x14026e8b0
// BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>::BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026e8c0 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_ctor_5(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14026e8c0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026e920
// BSTArray<NVFlex::CollisionObjectInfo,BSTArrayHeapAllocator>::BSTArray<NVFlex::CollisionObjectInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14026e930 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14026e930

// @f4 0x14026e940
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14026e950 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14026e950

// @f4 0x14026e960
// BSTArray<FlexExtForceField,NVFlex::PinnedArrayAllocator>::BSTArray<FlexExtForceField,NVFlex::PinnedArrayAllocator>   bstarray.inl:43
namespace f4m_14026e970 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_8(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14026e970

// @f4 0x14026e990
// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14026e9a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14026e9a0

// @f4 0x14026e9b0
// BSTArray<NVFlex::Quaternion,BSTArrayHeapAllocator>::BSTArray<NVFlex::Quaternion,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14026e9c0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14026e9c0

// @f4 0x14026e9d0
// BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>::BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026e9e0 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_ctor_11(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14026e9e0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026ea40
// BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>::BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>   bstarray.inl:43
namespace f4m_14026ea50 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_12(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14026ea50

// @f4 0x14026ea70
// BSTArray<NVFlex::Triangle,NVFlex::PinnedArrayAllocator>::BSTArray<NVFlex::Triangle,NVFlex::PinnedArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026ea80 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_ctor_13(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 12);
    return storage;
}
}   // namespace f4m_14026ea80
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026eae0
// BSTArray<hknpBodyId,BSTArrayHeapAllocator>::BSTArray<hknpBodyId,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14026eaf0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_14(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14026eaf0

// @f4 0x14026eb00
// BSTArray<NiPoint3,NVFlex::PinnedArrayAllocator>::BSTArray<NiPoint3,NVFlex::PinnedArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026eb10 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_ctor_15(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 12);
    return storage;
}
}   // namespace f4m_14026eb10
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026eb70
// BSTArray<NiPoint3,NVFlex::PinnedArrayAllocator>::BSTArray<NiPoint3,NVFlex::PinnedArrayAllocator>   bstarray.inl:43
namespace f4m_14026eb80 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_16(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14026eb80

// @f4 0x14026eba0
// BSTArray<NiPoint4,BSTArrayHeapAllocator>::BSTArray<NiPoint4,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14026ebb0 {
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

// A heap-allocated BSTArray: the allocator block, then the element count.
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArray* BSTArray_ctor_17();
};

// Constructs the allocator, then the element count.
HeapArray* HeapArray::BSTArray_ctor_17()
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace f4m_14026ebb0

// @f4 0x14026ebc0
// BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>::BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026ebd0 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<NVFlex::PinnedArrayAllocator>* BSTArray_ctor_18(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14026ebd0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026ef50
// NVFlex::CollisionGeometryCache::CollisionGeometryCache   collisiongeometrycache.h:98
namespace f4m_14026ef60 {
void BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern uint32_t DAT_1436de4d0;
extern uint32_t DAT_1436de4d4;
extern uint32_t DAT_1436de4d8;

namespace NVFlex {

class PinnedArrayAllocator : public BSTArrayHeapAllocator {
public:
    PinnedArrayAllocator()
    {
        data = 0;
        capacity = 0;
    }
};

struct HeapArray_14026ef60 {
    HeapArray_14026ef60()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <uint32_t ItemSize, uint32_t Reserve>
struct PinnedArray_14026ef60 {
    PinnedArray_14026ef60()
    {
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<PinnedArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, Reserve, ItemSize);
    }

    PinnedArrayAllocator allocator;
    BSTArrayBase base;
};

struct MapTable_14026ef60 {
    MapTable_14026ef60() : entries(0) {}

    void* entries;
};

struct HashMap_14026ef60 {
    HashMap_14026ef60(uint32_t* end) : capacity(0), freeCount(0), good(0) { sentinel = end; }

    char pad00[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    uint32_t* sentinel;
    uint64_t pad20;
    MapTable_14026ef60 table;
};

class CollisionGeometryCache {
public:
    CollisionGeometryCache();

    HeapArray_14026ef60 objectInfoArray;
    HashMap_14026ef60 objectMap;
    HashMap_14026ef60 meshMap;
    HashMap_14026ef60 meshUsage;
    PinnedArray_14026ef60<12, 0> triangleIndices;
    PinnedArray_14026ef60<12, 0> triangleVertices;
    PinnedArray_14026ef60<16, 0x8000> shapeGeometries;
    PinnedArray_14026ef60<4, 0x1000> shapeFlags;
    PinnedArray_14026ef60<4, 0x1000> shapeOffsets;
    PinnedArray_14026ef60<16, 0x1000> shapeAabbMins;
    PinnedArray_14026ef60<16, 0x1000> shapeAabbMaxs;
    PinnedArray_14026ef60<16, 0x1000> shapePositions;
    PinnedArray_14026ef60<16, 0x1000> shapeRotations;
    PinnedArray_14026ef60<16, 0x1000> shapePrevPositions;
    PinnedArray_14026ef60<16, 0x1000> shapePrevRotations;
    int updateCounter;
};

// src: PC_PDB_2019 0x14026ef60
CollisionGeometryCache::CollisionGeometryCache()
    : objectMap(&DAT_1436de4d0), meshMap(&DAT_1436de4d4), meshUsage(&DAT_1436de4d8), updateCounter(0)
{
}

}
}   // namespace f4m_14026ef60

// @f4 0x14026f400
// BSTArray<int,BSTArrayHeapAllocator>::~BSTArray<int,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14026f410 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IntArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14026f410

// @f4 0x14026f440
// BSTArray<float,NVFlex::PinnedArrayAllocator>::~BSTArray<float,NVFlex::PinnedArrayAllocator>   bstarray.inl:155
namespace f4m_14026f450 {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_dtor_3(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14026f450

// @f4 0x14026f470
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::~BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14026f480 {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_Simulation_ExplosionArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14026f480

// @f4 0x14026f4b0
// BSTArray<FlexExtForceField,NVFlex::PinnedArrayAllocator>::~BSTArray<FlexExtForceField,NVFlex::PinnedArrayAllocator>   bstarray.inl:155
namespace f4m_14026f4c0 {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_dtor_5(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14026f4c0

// @f4 0x14026f4e0
// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::~BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14026f4f0 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class NVFlex
{
public:
    class Simulation
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct Instance
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            NiPointer<NiRefObject> unk30;
            uint64_t unk38;
        };
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14026f4f0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_14026f4f0

// @f4 0x14026f560
// BSTArray<NVFlex::Quaternion,BSTArrayHeapAllocator>::~BSTArray<NVFlex::Quaternion,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14026f570 {
struct NVFlex_Quaternion;  // NVFlex::Quaternion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>
struct NVFlex_QuaternionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_QuaternionArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14026f570

// @f4 0x14026f5a0
// BSTArray<hknpBodyId,BSTArrayHeapAllocator>::~BSTArray<hknpBodyId,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14026f5b0 {
struct HknpBodyId;  // hknpBodyId
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HknpBodyIdArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14026f5b0

// @f4 0x14026f5e0
// BSTArray<NiPoint4,BSTArrayHeapAllocator>::~BSTArray<NiPoint4,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14026f5f0 {
struct NiPoint4;  // NiPoint4
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint4, BSTArrayHeapAllocator>
struct NiPoint4Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint4Array::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14026f5f0

// @f4 0x14026f670
// NiPointer<NVFlex::DebrisRenderer>::operator=   nismartpointer.h:155
namespace f4m_14026f680 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14026f680

// @f4 0x14026f6b0
// NVFlex::Simulation::Instance::operator=
namespace f4m_14026f6c0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14026f6c0_78 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t Simulation_Instance_op_assign(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value101;
    const uint32_t value201 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value201;
    const uint32_t value261 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value261;
    const uint32_t value321 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value321;
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value381;
    const uint32_t value441 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value441;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value501;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value561;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value621;
    const uint32_t value681 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value681;
    const uint32_t value741 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value741;
    const uint64_t value801 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value801 == value841)) {
        if (!(value841 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value841)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value841;
        if (!(value801 == 0)) {
            const uint32_t atomicValue1111 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value801)->value));
            if (!(atomicValue1111 != 0)) {
                const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(value801);
                reinterpret_cast<DispatchInterface14026f6c0_78*>(value801)->Invoke();
            }
        }
    }
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value1231;
    return arg1;
}
}   // namespace f4m_14026f6c0

// @f4 0x14026f8d0
// BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::`scalar deleting destructor'
namespace f4m_14026f8e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14026f8e0

// @f4 0x14026f920
// NVFlex::Simulation::Instance::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_14026f930 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

uint8_t* Simulation_Instance_scalar_deleting_destructor(uint8_t* object, unsigned int flags)
{
    NiRefObject* referenced = *reinterpret_cast<NiRefObject**>(object + 0x30);
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14026f930
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x14026f9a0
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14026f9b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_TYPE_DEFAULT = 0
    };

    NiPoint3 Point1;          // 00
    NiPoint3 Point2;          // 0C
    float fRadius;            // 18
    float fCost;              // 1C
    AVOID_NODE_TYPE eType;    // 20

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:

    unsigned int Add_14026f9b0(const T& aValue);
};

// src: PC_PDB_2019 0x14026f9b0
template <>
unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add_14026f9b0(const BSPathingAvoidNode& aValue)
{
    unsigned int currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(BSPathingAvoidNode));
    if (index != 0xFFFFFFFF)
        new (static_cast<BSPathingAvoidNode*>(data) + index) BSPathingAvoidNode(aValue);
    return index;
}
}   // namespace f4m_14026f9b0

// @f4 0x14026fa40
// BSTArray<FlexExtForceField,NVFlex::PinnedArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14026fa50 {
// Appends a copy of a force field to an array kept in pinned memory.

namespace NVFlex {

// A BSTArray block in memory pinned for the Flex solver.  src: RTTI (class key)
class PinnedArrayAllocator {
public:
    // src: PC_PDB_2019 0x14026ad40
    bool Allocate(uint32_t count, uint32_t itemSize);

    void* data;
    uint32_t capacity;
};

}

// A force field applied to Flex particles.  src: PC_PDB_2019 (class name)
struct FlexExtForceField {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

// src: PC_PDB_2019 0x14026fa50
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::Add(const T& item)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xFFFFFFFF) {
        new (static_cast<T*>(this->data) + index) T(item);
    }
    return index;
}

template uint32_t BSTArray<FlexExtForceField, NVFlex::PinnedArrayAllocator>::Add(const FlexExtForceField& item);
}   // namespace f4m_14026fa50

// @f4 0x14026fae0
// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14026faf0 {
uint64_t BSTArray_ConstructItems(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_Add(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x40));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_14026faf0

// @f4 0x14026fb50
// BSTArray<hknpBodyId,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14026fb60 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_2(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_14026fb60

// @f4 0x14026fbb0
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14026fbc0 {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_Simulation_ExplosionArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 36  /* sizeof(NVFlex::Simulation::Explosion) */);
}
}   // namespace f4m_14026fbc0

// @f4 0x14026fbf0
// BSTArray<FlexExtForceField,NVFlex::PinnedArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14026fc00 {
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c67f28[];

uint64_t BSTArray_AddUninitialized(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c67f28);
    const uint64_t callResult1 = BSTArrayBase_AddUninitialized((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value1, 0x2c);
    return callResult1;
}
}   // namespace f4m_14026fc00

// @f4 0x14026fc30
// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14026fc40 {
struct NVFlex_Simulation_Instance;  // NVFlex::Simulation::Instance

// BSTArray<NVFlex::Simulation::Instance, BSTArrayHeapAllocator>
struct NVFlex_Simulation_InstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_Simulation_InstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(NVFlex::Simulation::Instance) */);
}
}   // namespace f4m_14026fc40

// @f4 0x14026fc70
// BSTArray<hknpBodyId,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14026fc80 {
struct HknpBodyId;  // hknpBodyId

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpBodyIdArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(hknpBodyId) */);
}
}   // namespace f4m_14026fc80

// @f4 0x14026fcb0
// BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::Allocate   bstarray.h:838
namespace f4m_14026fcc0 {
class PinnedArrayAllocator;
void NVFlex_PinnedArrayAllocator_Allocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Allocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Allocate()
{
    NVFlex_PinnedArrayAllocator_Allocate(allocator);
}
}   // namespace f4m_14026fcc0

// @f4 0x14026fcc0
// BSTArray<int,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026fcd0 {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IntArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026fcd0

// @f4 0x14026fcf0
// BSTArray<float,NVFlex::PinnedArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026fd00 {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14026fd00

// @f4 0x14026fd20
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026fd30 {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_Simulation_ExplosionArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026fd30

// @f4 0x14026fd50
// BSTArray<FlexExtForceField,NVFlex::PinnedArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026fd60 {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_2(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14026fd60

// @f4 0x14026fd80
// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026fd90 {
struct NVFlexQuaternion
{
    float x;
    float y;
    float z;
    float w;
};

// Scene object whose reference count sits after the vtable; the second virtual
// slot drops a reference. // src: PDB 1.10.155
class NiAVObject
{
public:
    virtual void FirstVirtual() {}
    virtual void Release() {}
    long uiRefCount; // 0x08
};

struct NiPointer
{
    NiAVObject* pObject; // 0x00
};

// One vertex-simulation instance, 0x40 bytes; the node pointer sits at 0x30. // src: PDB 1.10.155
struct NVFlexSimulationInstance
{
    NVFlexQuaternion rotation; // 0x00
    NiPoint3 translation;      // 0x10
    int group;                 // 0x1c
    int particleOffset;        // 0x20
    int sleepCounter;          // 0x24
    float lifetime;            // 0x28
    NiPointer node;            // 0x30
    void* debris;              // 0x38
};

// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct NVFlexInstanceArray
{
    NVFlexSimulationInstance* pBuffer; // 0x00
    unsigned __int64 reserved;         // 0x08
    unsigned int iSize;                // 0x10
};

// BSTArrayHeapAllocator::Deallocate // src: PDB 1.10.155
void BSTArrayHeapAllocator_Deallocate(NVFlexInstanceArray* apArray);

// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::Clear // src: PDB 1.10.155
void BSTArray_Clear_3(NVFlexInstanceArray* this_, bool abFreeMemory)
{
    NVFlexSimulationInstance* pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                NiAVObject* pObject = pBuffer->node.pObject;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->Release();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_14026fd90

// @f4 0x14026fe00
// BSTArray<NVFlex::Quaternion,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026fe10 {
struct NVFlex_Quaternion;  // NVFlex::Quaternion

// BSTArray<NVFlex::Quaternion, BSTArrayHeapAllocator>
struct NVFlex_QuaternionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_QuaternionArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026fe10

// @f4 0x14026fe30
// BSTArray<hknpBodyId,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026fe40 {
struct HknpBodyId;  // hknpBodyId

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HknpBodyIdArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026fe40

// @f4 0x14026fe60
// BSTArray<NiPoint4,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026fe70 {
struct NiPoint4;  // NiPoint4

// BSTArray<NiPoint4, BSTArrayHeapAllocator>
struct NiPoint4Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint4Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026fe70

// @f4 0x14026fff0
// BSTArray<int,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140270000 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems()
{
}
}   // namespace f4m_140270000

// @f4 0x140270000
// BSTArray<float,NVFlex::PinnedArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140270010 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_2()
{
}
}   // namespace f4m_140270010

// @f4 0x140270010
// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140270020 {
struct Entry
{
    uint64_t value0;
    uint64_t value1;
    uint8_t unknown010[0x20];
    uint64_t value30;
    uint8_t unknown038[8];
};

struct EntryArray
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems_3(EntryArray* object, uint32_t start, uint32_t count)
{
    Entry* entry = &object->entries[start];
    if (count != 0)
    {
        uint64_t remaining = count;
        uint64_t zero = 0;
        do
        {
            if (entry != nullptr)
            {
                entry->value0 = zero;
                entry->value1 = zero;
                entry->value30 = zero;
            }
            ++entry;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140270020

// @f4 0x140270040
// BSTArray<NVFlex::Quaternion,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140270050 {
// A 16-byte entry of the table.  src: reasoned name
struct TableEntry {
    const void* first;   // 0x00
    const void* second;  // 0x08
};

// The table owning the entries: the base pointer at +0x08.  src: reasoned name
struct EntryTable {
    TableEntry* entries;  // 0x00
};

// Clears the two pointers of each of the count entries starting at the given index.
// src: reasoned name
void BSTArray_ConstructDefaultItems_4(EntryTable* self, uint32_t index, uint32_t count)
{
    TableEntry* entry = &self->entries[index];
    if (count != 0) {
        uint64_t remaining = count;
        do {
            if (entry != NULL) {
                entry->first = NULL;
                entry->second = NULL;
            }
            ++entry;
        } while (--remaining);
    }
}
}   // namespace f4m_140270050

// @f4 0x140270070
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140270080 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_5()
{
}
}   // namespace f4m_140270080

// @f4 0x140270080
// BSTArray<NiPoint3,NVFlex::PinnedArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140270090 {
// Empty no-op stub.
void __stdcall BSTArray_ConstructDefaultItems_6() {}
}   // namespace f4m_140270090

// @f4 0x140270090
// BSTArray<NiPoint4,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1402700a0 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_7()
{
}
}   // namespace f4m_1402700a0

// @f4 0x1402700a0
// BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::Deallocate   bstarray.h:847
namespace f4m_1402700b0 {
class PinnedArrayAllocator;
void NVFlex_PinnedArrayAllocator_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    NVFlex_PinnedArrayAllocator_Deallocate(allocator);
}
}   // namespace f4m_1402700b0

// @f4 0x1402700b0
// BSTArray<int,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402700c0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1402700c0

// @f4 0x1402700c0
// BSTArray<float,NVFlex::PinnedArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402700d0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1402700d0

// @f4 0x1402700d0
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402700e0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1402700e0

// @f4 0x1402700e0
// BSTArray<FlexExtForceField,NVFlex::PinnedArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402700f0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_1402700f0

// @f4 0x1402700f0
// BSTArray<NVFlex::Simulation::Instance,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140270100 {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct Slot_140270100
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    RefCountedObject* object;
    void* unk38;
};

struct SlotOwner_140270100
{
    Slot_140270100* slots;
};

void BSTArray_DestructItems_5(SlotOwner_140270100* owner, uint32_t index, uint32_t count)
{
    Slot_140270100* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->unk08();
        ++slot;
    }
}
}   // namespace f4m_140270100

// @f4 0x140270180
// BSTArray<int,NVFlex::PinnedArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140270190 {
extern const void* const DAT_142c67f28[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReservePinnedArrayFor4ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c67f28, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0x4);
}
}   // namespace f4m_140270190

// @f4 0x1402701c0
// BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1402701d0 {
struct DispatchView1402701d0 { const void* dispatch; void* receiver; };
extern const char DAT_142c67f28[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1402701d0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView1402701d0 view = { DAT_142c67f28, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 0x10);
}
}   // namespace f4m_1402701d0

// @f4 0x140270200
// BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140270210 {
struct DispatchView140270210 { const void* dispatch; void* receiver; };
extern const char DAT_142c67f28[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView140270210* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_2(void* self, uint32_t index)
{
    DispatchView140270210 view = { DAT_142c67f28, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 0x10);
}
}   // namespace f4m_140270210

// @f4 0x140270240
// BSTArray<NVFlex::Triangle,NVFlex::PinnedArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140270250 {
extern const void* const DAT_142c67f28[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReservePinnedArrayForCByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c67f28, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0xc);
}
}   // namespace f4m_140270250

// @f4 0x140270280
// BSTArray<NiPoint3,NVFlex::PinnedArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140270290 {
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c67f28[];

uint64_t BSTArray_InitialReserve_3(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c67f28);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(arg2), 12);
    return callResult1;
}
}   // namespace f4m_140270290

// @f4 0x1402702c0
// BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1402702d0 {
struct DispatchView1402702d0 { const void* dispatch; void* receiver; };
extern const char DAT_142c67f28[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1402702d0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_4(void* self, uint32_t index)
{
    DispatchView1402702d0 view = { DAT_142c67f28, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 0x10);
}
}   // namespace f4m_1402702d0

// @f4 0x140270300
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140270310 {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NVFlex_Simulation_ExplosionArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 36  /* sizeof(NVFlex::Simulation::Explosion) */);
}
}   // namespace f4m_140270310

// @f4 0x140270330
// FlexExtSmoothTimeStepper::Pull   flexext.h:418
namespace f4m_140270340 {
struct FlexExtSmoothTimeStepper
{
    float mData[128];
    int mCount;
    float mMaxDt;

    float Pull() const;
};

// src: PC_PDB_2019 0x140270340
float FlexExtSmoothTimeStepper::Pull() const
{
    int count = mCount < 128 ? mCount : 128;
    if (count == 0)
        return 0.0f;

    float sum = 0.0f;
    for (int i = 0; i < count; ++i)
        sum += mData[i];

    return sum / count;
}
}   // namespace f4m_140270340

// @f4 0x1402703c0
// FlexExtSmoothTimeStepper::Push   flexext.h:410
namespace f4m_1402703d0 {
struct SampleBuffer_1402703d0
{
    void FlexExtSmoothTimeStepper_Push(float value);

    float samples[128];     // 0x000
    int32_t count;          // 0x200
    float maximum;          // 0x204
};

void SampleBuffer_1402703d0::FlexExtSmoothTimeStepper_Push(float value)
{
    int index = count % 128;
    if (value >= maximum)
        value = maximum;
    samples[index] = value;
    ++count;
}
}   // namespace f4m_1402703d0

// @f4 0x140270400
// CFilter::QNoCollision   bhkcollisionfilter.h:98
namespace f4m_140270410 {
struct Object_140270410
{
    uint32_t CFilter_QNoCollision() const;

    uint32_t unkBits : 14; // 0x00
    uint32_t flag : 1;    // bit 14
};

// Returns flag bit 14.
uint32_t Object_140270410::CFilter_QNoCollision() const
{
    return flag;
}
}   // namespace f4m_140270410

// @f4 0x140270410
// BSTScatterTableKernel<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatt   bstscattertable.h:163
namespace f4m_140270420 {
// src: reasoned name

extern unsigned char DAT_1436de4d8[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436de4d8;
}
}   // namespace f4m_140270420

// @f4 0x140270420
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache:   bstscattertable.h:163
namespace f4m_140270430 {
extern char DAT_1436de4d4;

char *BSTScatterTableKernel_QTerminatorAddr_2() { return &DAT_1436de4d4; }
}   // namespace f4m_140270430

// @f4 0x140270430
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpB   bstscattertable.h:163
namespace f4m_140270440 {
extern void* DAT_1436de4d0;

// Returns the address of the global slot DAT_1436de4d0.
void** BSTScatterTableKernel_QTerminatorAddr_3()
{
    return &DAT_1436de4d0;
}
}   // namespace f4m_140270440

// @f4 0x140270440
// BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator>::Reallocate   bstarray.h:844
namespace f4m_140270450 {
class PinnedArrayAllocator;
void NVFlex_PinnedArrayAllocator_Reallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Reallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Reallocate()
{
    NVFlex_PinnedArrayAllocator_Reallocate(allocator);
}
}   // namespace f4m_140270450

// @f4 0x140270450
// NiPointer<NVFlex::DebrisRenderer>::Release   nismartpointer.h:82
namespace f4m_140270460 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140270460 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140270460 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_140270460* a_object);
};

void Object_140270460::NiPointer_Release(Inner_140270460* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140270460

// @f4 0x140270470
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140270480 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 36);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140270480

// @f4 0x140270650
// BSTArray<int,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140270660 {
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool IntArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 4  /* sizeof(int) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 4  /* sizeof(int) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140270660

// @f4 0x1402706e0
// BSTArray<float,NVFlex::PinnedArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1402706f0 {
namespace NVFlex
{
    // The block allocator of the Flex simulation's arrays.  src: PC_PDB_2019 (class layout)
    class PinnedArrayAllocator
    {
    public:
        // src: PC_PDB_2019 0x14026ad40
        bool Allocate(uint32_t auiMinNewSize, uint32_t auiElemSize);
        // src: PC_PDB_2019 0x14026ad90
        bool Reallocate(uint32_t aMinNewSizeInItems, uint32_t aFrontCopyCount, uint32_t aShiftCount, uint32_t aBackCopyCount,
                        uint32_t aElemSize);

        void* pBuffer;
        uint32_t uiAllocSize;
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->pBuffer) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T;
        }
    }

    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->pBuffer) + index;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->pBuffer);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        // Already the requested size; the game sets the flag here as well.
        result = true;
    } else if (aiNewSize > this->uiAllocSize) {
        if (this->uiAllocSize == 0) {
            result = this->Allocate(aiNewSize, sizeof(T));
        } else {
            result = this->Reallocate(aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

// src: PC_PDB_2019 0x1402706f0
template bool BSTArray<float, NVFlex::PinnedArrayAllocator>::SetSize(uint32_t);
}   // namespace f4m_1402706f0

// @f4 0x1402708b0
// BSTArray<NVFlex::Quaternion,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1402708c0 {
// addr: 0x14025cae0
// src: public symbol name, PC_PDB_2019 0x14025cae0

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

// NVFlex::Quaternion
struct Quaternion_14025cae0
{
    Quaternion_14025cae0() : q0(0), q1(0) {}
    uint64_t q0;
    uint64_t q1;
};

// NVFlex::PinnedArrayAllocator
struct PinnedArrayAllocator_14025cae0
{
    // Allocate
    bool BSTArrayHeapAllocator_Allocate(unsigned int auiCount, unsigned int auiElemSize);
    // Reallocate
    bool BSTArrayHeapAllocator_Reallocate(unsigned int auiCount, unsigned int auiOldSize, unsigned int auiStart, unsigned int auiShift, unsigned int auiElemSize);
    void* pData;
    unsigned int uiCapacity;
};

// BSTArray of NVFlex::Quaternion with NVFlex::PinnedArrayAllocator
struct QuatArray_14025cae0 : public PinnedArrayAllocator_14025cae0
{
    unsigned int uiSize;

    // SetSize
    bool BSTArray_SetSize(unsigned int aiNewSize);
};

static inline void ConstructItems(Quaternion_14025cae0* apItems, unsigned int auiCount)
{
    if (auiCount)
    {
        size_t uiLeft = auiCount;
        do
        {
            new (apItems) Quaternion_14025cae0;
            ++apItems;
        } while (--uiLeft);
    }
}

bool QuatArray_14025cae0::BSTArray_SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
    else
    {
        unsigned int uiOldSize = uiSize;
        if (aiNewSize == uiOldSize)
        {
            bResult = true;
        }
        else
        {
            unsigned int uiOldCapacity = uiCapacity;
            if (aiNewSize > uiOldCapacity)
            {
                if (uiOldCapacity == 0)
                {
                    bResult = BSTArrayHeapAllocator_Allocate(aiNewSize, sizeof(Quaternion_14025cae0));
                }
                else
                {
                    bResult = BSTArrayHeapAllocator_Reallocate(aiNewSize, uiOldSize, 0, 0, sizeof(Quaternion_14025cae0));
                }
                if (bResult)
                {
                    ConstructItems((Quaternion_14025cae0*)pData + uiSize, aiNewSize - uiSize);
                }
            }
            else if (aiNewSize >= uiOldSize)
            {
                ConstructItems((Quaternion_14025cae0*)pData + uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    if (bResult)
    {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1402708c0

// @f4 0x1402709a0
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1402709b0 {
struct NiPoint3;  // NiPoint3
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint3Array::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 12  /* sizeof(NiPoint3) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1402709b0

// @f4 0x140270a30
// BSTArray<NiPoint3,NVFlex::PinnedArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_140270a40 {
struct NiPoint3;  // NiPoint3
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool NVFlex_PinnedArrayAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool NVFlex_PinnedArrayAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTArray_SetSize_2(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint3Array::BSTArray_SetSize_2(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = NVFlex_PinnedArrayAllocator_Allocate(this, newSize, 12  /* sizeof(NiPoint3) */);
        } else {
            result = NVFlex_PinnedArrayAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140270a40

// @f4 0x140270ac0
// BSTArray<NiPoint4,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140270ad0 {
struct NiPoint4;  // NiPoint4
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint4, BSTArrayHeapAllocator>
struct NiPoint4Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint4Array::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(NiPoint4) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(NiPoint4) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140270ad0

// @f4 0x140270ca0
// hknpWorld::getBodyIterator   hknpworld.inl:128
namespace f4m_140270cb0 {
class hknpThreadSafetyCheck
{
public:
	void acquireReadAccess();
	void releaseReadAccess();
};

struct hknpBody
{
	uint8_t unk00[0x40];
	uint32_t m_flags;
	uint8_t unk44[0x90 - 0x44];
	bool isAddedToWorld() const { return (m_flags & 3) != 0; }
};

class hknpBodyManager
{
public:
	class BodyIterator
	{
	public:
		BodyIterator(const hknpBodyManager& manager) : m_bodyManager(manager), m_bodyIndex(0) { next(); }
		void next()
		{
			const int peak = m_bodyManager.m_peakBodyIndex;
			for (m_bodyIndex++; m_bodyIndex <= peak; m_bodyIndex++)
			{
				if (m_bodyManager.m_bodies[m_bodyIndex].isAddedToWorld())
					return;
			}
			m_bodyIndex = -1;
		}
		const hknpBodyManager& m_bodyManager;
		int m_bodyIndex;
	};

	uint8_t unk00[0x10];
	hknpBody* m_bodies;
	uint8_t unk18[0x60 - 0x18];
	int m_peakBodyIndex;
};

struct ReadAccessGuard
{
	ReadAccessGuard(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
	~ReadAccessGuard() { check.releaseReadAccess(); }
	hknpThreadSafetyCheck& check;
};

class hknpWorld
{
public:
	uint8_t unk00[0x10];
	hknpBodyManager m_bodyManager;
	uint8_t unk78[0x690 - 0x78];
	hknpThreadSafetyCheck m_readWriteCheck;
	hknpBodyManager::BodyIterator getBodyIterator() const;
};

// src: PC_PDB_2019 0x140270cb0
hknpBodyManager::BodyIterator hknpWorld::getBodyIterator() const
{
	ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_readWriteCheck));
	return hknpBodyManager::BodyIterator(m_bodyManager);
}
}   // namespace f4m_140270cb0

// @f4 0x1429bdcf0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429bdd00 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429bdd00

// @f4 0x1429bdd20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429bdd30 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429bdd30

// @f4 0x1429bdd30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bdd40 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bdd40

// @f4 0x1429bdd40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429bdd50 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bdd50

// @f4 0x1429bdd50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bdd60 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429bdd60

// @f4 0x1429bdd60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429bdd70 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429bdd70

// @f4 0x1429bdd70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429bdd80 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429bdd80

// @f4 0x1429bdd80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429bdd90 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429bdd90

// @f4 0x1429bdda0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429bddb0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429bddb0

// @f4 0x1429bddc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bddd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bddd0

// @f4 0x1429bddd0
// NVFlex::`dynamic initializer for 'default_collisionDistance''   defaults.h:22
namespace f4m_1429bdde0 {
extern float default_radius_f;
extern float DAT_142c4b1a0;
extern float default_collisionDistance_f;

void NVFlex_init_default_collisionDistance()
{
	default_collisionDistance_f = DAT_142c4b1a0 * default_radius_f;
}
}   // namespace f4m_1429bdde0

// @f4 0x1429bddf0
// NVFlex::`dynamic initializer for 'default_gravity''   defaults.h:37
namespace f4m_1429bde00 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c20;
extern float default_gravity_f;

void NVFlex_init_default_gravity()
{
	default_gravity_f = DAT_142c66c20 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bde00

// @f4 0x1429bde10
// NVFlex::`dynamic initializer for 'default_maxSpeed''   defaults.h:28
namespace f4m_1429bde20 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c1c;
extern float default_maxSpeed_f;

void NVFlex_init_default_maxSpeed()
{
	default_maxSpeed_f = DAT_142c66c1c * fHk2BSScaleSC;
}
}   // namespace f4m_1429bde20

// @f4 0x1429bde30
// NVFlex::`dynamic initializer for 'default_radius''   defaults.h:20
namespace f4m_1429bde40 {
extern float fHk2BSScaleSC;
extern float DAT_142c54428;
extern float default_radius_f;

void NVFlex_init_default_radius()
{
	default_radius_f = DAT_142c54428 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bde40

// @f4 0x1429bde50
// NVFlex::`dynamic initializer for 'default_sleepThreshold''   defaults.h:32
namespace f4m_1429bde60 {
extern float default_radius_f;
extern float DAT_142c56178;
extern float default_sleepThreshold_f;

void NVFlex_init_default_sleepThreshold()
{
	default_sleepThreshold_f = DAT_142c56178 * default_radius_f;
}
}   // namespace f4m_1429bde60

// @f4 0x1429bde70
// NVFlex::`dynamic initializer for 'default_solidRestDistance''   defaults.h:33
namespace f4m_1429bde80 {
extern float default_radius_f;
extern float default_solidRestDistance_f;

void NVFlex_init_default_solidRestDistance()
{
    default_solidRestDistance_f = default_radius_f;
}
}   // namespace f4m_1429bde80

// @f4 0x1429bde90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429bdea0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429bdea0

// @f4 0x1429bdeb0
// NVFlex::`dynamic initializer for 'fKillRadius0''   simulation.cpp:69
namespace f4m_1429bdec0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INIPrefSettingCollection* SettingT_pCollection;

inline void INIPrefSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting NVFlex_fKillRadius0;
void SettingDestructor_fKillRadius0_NVFlex();
int atexit_f(void (*apFunc)());

// src: STRING "fKillRadius0:NVFlex"
void InitINIPrefSetting_fKillRadius0_NVFlex()
{
    INIPrefSettingCollection::Register(&NVFlex_fKillRadius0, 2000.0f);
    atexit_f(SettingDestructor_fKillRadius0_NVFlex);
}
}   // namespace f4m_1429bdec0

// @f4 0x1429bdf20
// NVFlex::`dynamic initializer for 'fKillRadius1''   simulation.cpp:70
namespace f4m_1429bdf30 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INIPrefSettingCollection* SettingT_pCollection;

inline void INIPrefSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting NVFlex_fKillRadius1;
void SettingDestructor_fKillRadius1_NVFlex();
int atexit_f(void (*apFunc)());

// src: STRING "fKillRadius1:NVFlex"
void InitINIPrefSetting_fKillRadius1_NVFlex()
{
    INIPrefSettingCollection::Register(&NVFlex_fKillRadius1, 3000.0f);
    atexit_f(SettingDestructor_fKillRadius1_NVFlex);
}
}   // namespace f4m_1429bdf30

// @f4 0x1429bdf90
// NVFlex::`dynamic initializer for 'fKillRadius2''   simulation.cpp:71
namespace f4m_1429bdfa0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INIPrefSettingCollection* SettingT_pCollection;

inline void INIPrefSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting NVFlex_fKillRadius2;
void SettingDestructor_fKillRadius2_NVFlex();
int atexit_f(void (*apFunc)());

// src: STRING "fKillRadius2:NVFlex"
void InitINIPrefSetting_fKillRadius2_NVFlex()
{
    INIPrefSettingCollection::Register(&NVFlex_fKillRadius2, 4000.0f);
    atexit_f(SettingDestructor_fKillRadius2_NVFlex);
}
}   // namespace f4m_1429bdfa0

// @f4 0x1429be000
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429be010 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429be010

// @f4 0x1429be020
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429be030 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429be030

// @f4 0x1429be040
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429be050 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429be050

// @f4 0x1429be060
// NVFlex::`dynamic initializer for 'iMaxNeighbors0''   simulation.cpp:75
namespace f4m_1429be070 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxNeighbors0;   // INIPrefSetting "iMaxNeighbors0:NVFlex"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void NVFlex_destroy_iMaxNeighbors0();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxNeighbors0:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxNeighbors0:NVFlex" (the key of the setting at NVFlex_iMaxNeighbors0)
void InitINIPrefSetting_iMaxNeighbors0_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&NVFlex_iMaxNeighbors0);
    etMemContextS = uiSaved;
    atexit_f(NVFlex_destroy_iMaxNeighbors0);
}
}   // namespace f4m_1429be070

// @f4 0x1429be0c0
// NVFlex::`dynamic initializer for 'iMaxNeighbors1''   simulation.cpp:76
namespace f4m_1429be0d0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxNeighbors1;   // INIPrefSetting "iMaxNeighbors1:NVFlex"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void NVFlex_destroy_iMaxNeighbors1();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxNeighbors1:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxNeighbors1:NVFlex" (the key of the setting at NVFlex_iMaxNeighbors1)
void InitINIPrefSetting_iMaxNeighbors1_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&NVFlex_iMaxNeighbors1);
    etMemContextS = uiSaved;
    atexit_f(NVFlex_destroy_iMaxNeighbors1);
}
}   // namespace f4m_1429be0d0

// @f4 0x1429be120
// NVFlex::`dynamic initializer for 'iMaxNeighbors2''   simulation.cpp:77
namespace f4m_1429be130 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxNeighbors2;   // INIPrefSetting "iMaxNeighbors2:NVFlex"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void NVFlex_destroy_iMaxNeighbors2();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxNeighbors2:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxNeighbors2:NVFlex" (the key of the setting at NVFlex_iMaxNeighbors2)
void InitINIPrefSetting_iMaxNeighbors2_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&NVFlex_iMaxNeighbors2);
    etMemContextS = uiSaved;
    atexit_f(NVFlex_destroy_iMaxNeighbors2);
}
}   // namespace f4m_1429be130

// @f4 0x1429be180
// NVFlex::`dynamic initializer for 'iMaxParticles0''   simulation.cpp:72
namespace f4m_1429be190 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxParticles0;   // INIPrefSetting "iMaxParticles0:NVFlex"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void NVFlex_destroy_iMaxParticles0();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxParticles0:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxParticles0:NVFlex" (the key of the setting at NVFlex_iMaxParticles0)
void InitINIPrefSetting_iMaxParticles0_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&NVFlex_iMaxParticles0);
    etMemContextS = uiSaved;
    atexit_f(NVFlex_destroy_iMaxParticles0);
}
}   // namespace f4m_1429be190

// @f4 0x1429be1e0
// NVFlex::`dynamic initializer for 'iMaxParticles1''   simulation.cpp:73
namespace f4m_1429be1f0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxParticles1;   // INIPrefSetting "iMaxParticles1:NVFlex"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void NVFlex_destroy_iMaxParticles1();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxParticles1:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxParticles1:NVFlex" (the key of the setting at NVFlex_iMaxParticles1)
void InitINIPrefSetting_iMaxParticles1_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&NVFlex_iMaxParticles1);
    etMemContextS = uiSaved;
    atexit_f(NVFlex_destroy_iMaxParticles1);
}
}   // namespace f4m_1429be1f0

// @f4 0x1429be240
// NVFlex::`dynamic initializer for 'iMaxParticles2''   simulation.cpp:74
namespace f4m_1429be250 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iMaxParticles2;   // INIPrefSetting "iMaxParticles2:NVFlex"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void NVFlex_destroy_iMaxParticles2();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxParticles2:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxParticles2:NVFlex" (the key of the setting at NVFlex_iMaxParticles2)
void InitINIPrefSetting_iMaxParticles2_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&NVFlex_iMaxParticles2);
    etMemContextS = uiSaved;
    atexit_f(NVFlex_destroy_iMaxParticles2);
}
}   // namespace f4m_1429be250

// @f4 0x1429be2a0
// NVFlex::`dynamic initializer for 'iQuality''   simulation.cpp:68
namespace f4m_1429be2b0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting NVFlex_iQuality;   // INIPrefSetting "iQuality:NVFlex"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void NVFlex_destroy_iQuality();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iQuality:NVFlex": registers it with the INIPrefSettingCollection.
// src: STRING "iQuality:NVFlex" (the key of the setting at NVFlex_iQuality)
void InitINIPrefSetting_iQuality_NVFlex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&NVFlex_iQuality);
    etMemContextS = uiSaved;
    atexit_f(NVFlex_destroy_iQuality);
}
}   // namespace f4m_1429be2b0

// @f4 0x1429be300
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429be310 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e1374;
extern "C" float DAT_1458e1378;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e1374 = v;
    DAT_1458e1378 = v;
}
}   // namespace f4m_1429be310

// @f4 0x1429be330
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429be340 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e1364;
extern "C" float DAT_1458e1368;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e1364 = v;
    DAT_1458e1368 = v;
}
}   // namespace f4m_1429be340

// @f4 0x142b61080
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b61090 {
class BSHandleRefObject142b61090 {
public:
    virtual ~BSHandleRefObject142b61090();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61090 {
    BSHandleRefObject142b61090* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61090 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61090()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61090* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61090* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61090

// @f4 0x142b610e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b610f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b610f0

// @f4 0x142b610f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b61100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b61100

// @f4 0x142b61100
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b61110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b61110

// @f4 0x142b61110
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b61120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b61120

// @f4 0x142b61120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b61130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b61130

// @f4 0x142b61130
// NVFlex::`dynamic atexit destructor for 'fKillRadius0''
namespace f4m_142b61140 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fKillRadius0:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_fKillRadius0;

void SettingDestructor_fKillRadius0_NVFlex()
{
    NVFlex_fKillRadius0 = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&NVFlex_fKillRadius0);

    Setting_dtor(&NVFlex_fKillRadius0);
}
}   // namespace f4m_142b61140

// @f4 0x142b61170
// NVFlex::`dynamic atexit destructor for 'fKillRadius1''
namespace f4m_142b61180 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fKillRadius1:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_fKillRadius1;

void SettingDestructor_fKillRadius1_NVFlex()
{
    NVFlex_fKillRadius1 = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&NVFlex_fKillRadius1);

    Setting_dtor(&NVFlex_fKillRadius1);
}
}   // namespace f4m_142b61180

// @f4 0x142b611b0
// NVFlex::`dynamic atexit destructor for 'fKillRadius2''
namespace f4m_142b611c0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fKillRadius2:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_fKillRadius2;

void SettingDestructor_fKillRadius2_NVFlex()
{
    NVFlex_fKillRadius2 = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&NVFlex_fKillRadius2);

    Setting_dtor(&NVFlex_fKillRadius2);
}
}   // namespace f4m_142b611c0

// @f4 0x142b611f0
// NVFlex::`dynamic atexit destructor for 'iMaxNeighbors0''
namespace f4m_142b61200 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iMaxNeighbors0:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iMaxNeighbors0;

void SettingDestructor_iMaxNeighbors0_NVFlex()
{
    NVFlex_iMaxNeighbors0 = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&NVFlex_iMaxNeighbors0);

    Setting_dtor(&NVFlex_iMaxNeighbors0);
}
}   // namespace f4m_142b61200

// @f4 0x142b61230
// NVFlex::`dynamic atexit destructor for 'iMaxNeighbors1''
namespace f4m_142b61240 {
struct PreferenceSettingStorage
{
    const void* vtable;
};

struct PreferenceCollectionStorage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Register(PreferenceSettingStorage* setting);
};

extern const void* DAT_142c556f0[];
extern PreferenceSettingStorage NVFlex_iMaxNeighbors1;
extern PreferenceCollectionStorage* SettingT_pCollection;
extern void SettingT_InitCollection();
extern void Setting_dtor(PreferenceSettingStorage* setting);

// src: reasoned name; registers the static preference setting located in this unit.
void RegisterStaticPreferenceSetting()
{
    NVFlex_iMaxNeighbors1.vtable = DAT_142c556f0;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&NVFlex_iMaxNeighbors1);
    Setting_dtor(&NVFlex_iMaxNeighbors1);
}
}   // namespace f4m_142b61240

// @f4 0x142b61270
// NVFlex::`dynamic atexit destructor for 'iMaxNeighbors2''
namespace f4m_142b61280 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iMaxNeighbors2:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iMaxNeighbors2;

void SettingDestructor_iMaxNeighbors2_NVFlex()
{
    NVFlex_iMaxNeighbors2 = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&NVFlex_iMaxNeighbors2);

    Setting_dtor(&NVFlex_iMaxNeighbors2);
}
}   // namespace f4m_142b61280

// @f4 0x142b612b0
// NVFlex::`dynamic atexit destructor for 'iMaxParticles0''
namespace f4m_142b612c0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iMaxParticles0:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iMaxParticles0;

void SettingDestructor_iMaxParticles0_NVFlex()
{
    NVFlex_iMaxParticles0 = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&NVFlex_iMaxParticles0);

    Setting_dtor(&NVFlex_iMaxParticles0);
}
}   // namespace f4m_142b612c0

// @f4 0x142b612f0
// NVFlex::`dynamic atexit destructor for 'iMaxParticles1''
namespace f4m_142b61300 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iMaxParticles1:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iMaxParticles1;

void SettingDestructor_iMaxParticles1_NVFlex()
{
    NVFlex_iMaxParticles1 = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&NVFlex_iMaxParticles1);

    Setting_dtor(&NVFlex_iMaxParticles1);
}
}   // namespace f4m_142b61300

// @f4 0x142b61330
// NVFlex::`dynamic atexit destructor for 'iMaxParticles2''
namespace f4m_142b61340 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iMaxParticles2:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iMaxParticles2;

void SettingDestructor_iMaxParticles2_NVFlex()
{
    NVFlex_iMaxParticles2 = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&NVFlex_iMaxParticles2);

    Setting_dtor(&NVFlex_iMaxParticles2);
}
}   // namespace f4m_142b61340

// @f4 0x142b61370
// NVFlex::`dynamic atexit destructor for 'iQuality''
namespace f4m_142b61380 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iQuality:NVFlex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *NVFlex_iQuality;

void SettingDestructor_iQuality_NVFlex()
{
    NVFlex_iQuality = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&NVFlex_iQuality);

    Setting_dtor(&NVFlex_iQuality);
}
}   // namespace f4m_142b61380
