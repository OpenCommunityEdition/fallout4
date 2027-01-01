#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "Setting.h"

// @f4 0x14083ef50
// VATSCamera::LookAtCameraState::LookAtCameraState   vatscamerastates.cpp:294
namespace f4m_14083ef60 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned, unsigned);
template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&base);
    }
    void reserve(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        BSTArrayBase_SetAllocSize(&base, allocator, storage.capacity, count, sizeof(T));
    }
    void push_back(T value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        unsigned i = base.AddUninitialized(allocator, storage.capacity, sizeof(T));
        if (i != ~0u) new (static_cast<T*>(storage.data) + i) T(value);
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
struct __declspec(align(16)) NiPoint4 { float x, y, z, w; };
struct __declspec(align(16)) NiMatrix3 {
    NiPoint4 rows[3];
    NiMatrix3(const NiMatrix3& rhs) {
        _mm_store_ps(&rows[0].x, _mm_load_ps(&rhs.rows[0].x));
        _mm_store_ps(&rows[1].x, _mm_load_ps(&rhs.rows[1].x));
        _mm_store_ps(&rows[2].x, _mm_load_ps(&rhs.rows[2].x));
    }
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
class TESObjectREFR;
class NiAVObject;
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
};
namespace BSSpring {
    template<class T> class SpringState {
    public:
        T Position, Velocity;
        float fSpringConstant;
        SpringState(const T& zero) : Position(zero), Velocity(zero), fSpringConstant(1.0f) {}
    };
}
class VATSCamera {
public:
    struct StateOutput {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
        StateOutput() : Rotation(NiMatrix3_IDENTITY), Translation(NiPoint3_ZERO), fFOV(0) {}
    };
    template<class T> class ModFuncSpringData {
    public:
        BSSpring::SpringState<T> SpringState;
        float fTimeDelta;
        ModFuncSpringData(const T& zero) : SpringState(zero), fTimeDelta(0) {}
    };
    struct ModFuncLookAtRefr {
        struct Data {
            const NiPointer<TESObjectREFR>& spTarget;
            BSSpring::SpringState<NiPoint3>& rPositionSpring;
            BSSpring::SpringState<float>& rMaxExtentSpring;
            float fTimeDelta;
            Data(const NiPointer<TESObjectREFR>& target, BSSpring::SpringState<NiPoint3>& position, BSSpring::SpringState<float>& extent)
                : spTarget(target), rPositionSpring(position), rMaxExtentSpring(extent), fTimeDelta(0) {}
        };
    };
    struct ModFuncStateCopy;
    struct ModFuncLookAtObject;
    struct ModFuncEulerAngleSpring;
    struct ModFuncFOVSpring;
    class ModifierBase {
    public:
        virtual ~ModifierBase();
    };
    template<class Func, class Data> class Modifier : public ModifierBase {
        Data& rData;
    public:
        Modifier(Data& data) : rData(data) {}
    };
    class BaseState {
    public:
        virtual ~BaseState();
        BSTArray<ModifierBase*> Mods;
    };
    class LookAtCameraState : public BaseState {
    public:
        NiPointer<TESObjectREFR> spLookAtTarget;
        NiPointer<NiAVObject> spLookAtPart;
        ModFuncSpringData<NiPoint3> RotationSpringData;
        ModFuncSpringData<float> FOVSpringData;
        ModFuncLookAtRefr::Data LookAtRefrData;
        StateOutput SavedOutput;
        BSSpring::SpringState<NiPoint3> TargetPositionSpring;
        BSSpring::SpringState<float> TargetMaxExtentSpring;
        Modifier<ModFuncStateCopy, StateOutput> CopyStateMod;
        Modifier<ModFuncLookAtRefr, ModFuncLookAtRefr::Data> LookAtRefrMod;
        Modifier<ModFuncLookAtObject, NiPointer<NiAVObject> > LookAtObjMod;
        Modifier<ModFuncEulerAngleSpring, ModFuncSpringData<NiPoint3> > RotationSpringMod;
        Modifier<ModFuncFOVSpring, ModFuncSpringData<float> > FOVSpringMod;
        LookAtCameraState();
    };
};

// src: PC_PDB_2019 0x14083ef60
VATSCamera::LookAtCameraState::LookAtCameraState()
    : RotationSpringData(NiPoint3_ZERO), FOVSpringData(0),
      LookAtRefrData(spLookAtTarget, TargetPositionSpring, TargetMaxExtentSpring),
      TargetPositionSpring(NiPoint3_ZERO), TargetMaxExtentSpring(0),
      CopyStateMod(SavedOutput), LookAtRefrMod(LookAtRefrData), LookAtObjMod(spLookAtPart),
      RotationSpringMod(RotationSpringData), FOVSpringMod(FOVSpringData) {
    Mods.reserve(5);
    Mods.push_back(&CopyStateMod);
    Mods.push_back(&LookAtRefrMod);
    Mods.push_back(&LookAtObjMod);
    Mods.push_back(&RotationSpringMod);
    Mods.push_back(&FOVSpringMod);
}
}   // namespace f4m_14083ef60

// @f4 0x14083f6e0
// VATSCamera::ActorLookCameraState::ActorLookCameraState   vatscamerastates.cpp:366
namespace f4m_14083f6f0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned, unsigned);
template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&base);
    }
    void reserve(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        BSTArrayBase_SetAllocSize(&base, allocator, storage.capacity, count, sizeof(T));
    }
    void push_back(T value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        unsigned i = base.AddUninitialized(allocator, storage.capacity, sizeof(T));
        if (i != ~0u) new (static_cast<T*>(storage.data) + i) T(value);
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
struct __declspec(align(16)) NiPoint4 { float x, y, z, w; };
struct __declspec(align(16)) NiMatrix3 {
    NiPoint4 rows[3];
    NiMatrix3(const NiMatrix3& rhs) {
        _mm_store_ps(&rows[0].x, _mm_load_ps(&rhs.rows[0].x));
        _mm_store_ps(&rows[1].x, _mm_load_ps(&rhs.rows[1].x));
        _mm_store_ps(&rows[2].x, _mm_load_ps(&rhs.rows[2].x));
    }
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
class Actor;
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
};
class VATSCamera {
public:
    struct StateOutput {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
        StateOutput() : Rotation(NiMatrix3_IDENTITY), Translation(NiPoint3_ZERO), fFOV(0) {}
    };
    struct ModFuncStateCopy;
    struct ModFuncLookAtEuler;
    class ModifierBase {
    public:
        virtual ~ModifierBase();
    };
    template<class Func, class Data> class Modifier : public ModifierBase {
        Data& rData;
    public:
        Modifier(Data& data) : rData(data) {}
    };
    class BaseState {
    public:
        virtual ~BaseState();
        BSTArray<ModifierBase*> Mods;
    };
    class ActorLookCameraState : public BaseState {
    public:
        StateOutput SavedOutput;
        NiPoint3 ActorEuler;
        NiPointer<Actor> spActor;
        Modifier<ModFuncStateCopy, StateOutput> CopyStateMod;
        Modifier<ModFuncLookAtEuler, NiPoint3> LookEulerMod;
        ActorLookCameraState();
    };
};

// src: PC_PDB_2019 0x14083f6f0
VATSCamera::ActorLookCameraState::ActorLookCameraState()
    : ActorEuler(NiPoint3_ZERO), CopyStateMod(SavedOutput), LookEulerMod(ActorEuler) {
    Mods.reserve(2);
    Mods.push_back(&CopyStateMod);
    Mods.push_back(&LookEulerMod);
}
}   // namespace f4m_14083f6f0

// @f4 0x142bc4120
// `dynamic atexit destructor for 'fVATSFOVSpring''
namespace f4m_142bc4130 {
// src: PC_PDB_2019 0x142a6f890: fVATSFOVSpring. One definition, two functions: its dynamic initializer 0x142a6f890 and its atexit
// destructor 0x142bc4130.
SettingT<INISettingCollection> fVATSFOVSpring("fVATSFOVSpring:VATS", 50.0f);
}   // namespace f4m_142bc4130

// @f4 0x142bc4160
// `dynamic atexit destructor for 'fVATSLookAtExtentSpring''
namespace f4m_142bc4170 {
// src: PC_PDB_2019 0x142a6f900: fVATSLookAtExtentSpring. One definition, two functions: its dynamic initializer 0x142a6f900 and its atexit
// destructor 0x142bc4170.
SettingT<INISettingCollection> fVATSLookAtExtentSpring("fVATSLookAtExtentSpring:VATS", 10.0f);
}   // namespace f4m_142bc4170

// @f4 0x142bc41a0
// `dynamic atexit destructor for 'fVATSLookAtPositionSpring''
namespace f4m_142bc41b0 {
// src: PC_PDB_2019 0x142a6f970: fVATSLookAtPositionSpring. One definition, two functions: its dynamic initializer 0x142a6f970 and its atexit
// destructor 0x142bc41b0.
SettingT<INISettingCollection> fVATSLookAtPositionSpring("fVATSLookAtPositionSpring:VATS", 10.0f);
}   // namespace f4m_142bc41b0

// @f4 0x142bc41e0
// `dynamic atexit destructor for 'fVATSRotationSpring''
namespace f4m_142bc41f0 {
// src: PC_PDB_2019 0x142a6f9e0: fVATSRotationSpring. One definition, two functions: its dynamic initializer 0x142a6f9e0 and its atexit
// destructor 0x142bc41f0.
SettingT<INISettingCollection> fVATSRotationSpring("fVATSRotationSpring:VATS", 120.0f);
}   // namespace f4m_142bc41f0

// @f4 0x142bc4220
// `dynamic atexit destructor for 'fVATSTargetSelectBorder''
namespace f4m_142bc4230 {
// src: PC_PDB_2019 0x142a6fa50: fVATSTargetSelectBorder. One definition, two functions: its dynamic initializer 0x142a6fa50 and its atexit
// destructor 0x142bc4230.
SettingT<INISettingCollection> fVATSTargetSelectBorder("fVATSTargetSelectBorder:VATS", 30.0f);
}   // namespace f4m_142bc4230

// @f4 0x142bc4260
// `dynamic atexit destructor for 'fVATSTargetSelectMinFOVDegrees''
namespace f4m_142bc4270 {
// src: PC_PDB_2019 0x142a6fac0: fVATSTargetSelectMinFOVDegrees. One definition, two functions: its dynamic initializer 0x142a6fac0 and its atexit
// destructor 0x142bc4270.
SettingT<INISettingCollection> fVATSTargetSelectMinFOVDegrees("fVATSTargetSelectMinFOVDegrees:VATS", 5.0f);
}   // namespace f4m_142bc4270
