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
