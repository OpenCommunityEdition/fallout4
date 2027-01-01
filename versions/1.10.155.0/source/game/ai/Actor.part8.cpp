#include "f4_common.h"
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "NiObject.h"
#include "BSFixedString.h"

// @f4 0x140d79800
// Actor::InitializeChairBedQuickPosition   actor.cpp:9741
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140d79810 {
#define NIPOINT3_SPECIAL_MEMBERS
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
namespace DirectX {
void XMScalarSinCos(float *, float *, float) throw();
}
struct RotationMatrix {
    __m128 m_pEntry[4];
    static __forceinline RotationMatrix MakeZRotation(float angle) {
        RotationMatrix matrix;
        float sine, cosine;
        DirectX::XMScalarSinCos(&sine, &cosine, -angle);
        __m128 cs = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
        matrix.m_pEntry[0] = cs;
        matrix.m_pEntry[1] = _mm_mul_ps(_mm_shuffle_ps(cs, cs, 0xe1), DirectX_g_XMNegateX);
        matrix.m_pEntry[2] = DirectX_g_XMIdentityR2;
        matrix.m_pEntry[3] = _mm_set_ps(1, 0, 0, 0);
        return matrix;
    }
};
class NiMatrix3 {
  public:
    struct Row {
        __m128 v;
        Row &operator=(__m128 rhs) {
            v = rhs;
            return *this;
        }
        Row &operator=(const Row &rhs) {
            v = rhs.v;
            return *this;
        }
    };
    Row m_pEntry[3];
    bool ToEulerAnglesZXY(float &, float &, float &) const throw();
    void Set(const RotationMatrix &r) {
        m_pEntry[0] = r.m_pEntry[0];
        m_pEntry[1] = r.m_pEntry[1];
        m_pEntry[2] = r.m_pEntry[2];
    }
};
class NiTransform {
  public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
    NiTransform(const NiPoint3 &offset, float heading) {
        translate = offset;
        rotate.Set(RotationMatrix::MakeZRotation(heading));
        scale = 1.0f;
    }
    NiTransform operator*(const NiTransform &) const throw();
};
class BSFurnitureMarker {
  public:
    NiPoint3 offset;
    char markerData[12];
    float heading;
};
class TESFurniture {
  public:
    const BSFurnitureMarker *GetMarker(unsigned) throw();
};
class TESObjectCELL : public TESForm {
  public:
    char cellData[0x24];
    unsigned char cCellState;
};
class BSHandleRefObject : public NiRefObject {
  public:
    void DecRefCount() {
        if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    struct Methods {
        void *baseMethods[140];
        void *(*Get3D)(TESObjectREFR *);
    };
    char referenceState[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    char placement[0x20];
    TESFurniture *pObjectReference;
    void *Get3D() { return (*reinterpret_cast<Methods **>(this))->Get3D(this); }
    bool IsPerch() const throw();
    void GetTransform(NiTransform &) const throw();
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned *, SmartPtr_14000ac90 &) throw();
struct SmartPtr_14000ac90 {
    TESObjectREFR *p;
    __forceinline SmartPtr_14000ac90(const unsigned *ahHandle) throw() : p(0) {
        ResolveHandle_14000ac90(ahHandle, *this);
    }
    ~SmartPtr_14000ac90() throw() {
        if (p)
            p->DecRefCount();
    }
    void Set(TESObjectREFR *value) throw() {
        TESObjectREFR *old = p;
        if (old != value) {
            if (value)
                value->IncRefCount();
            p = value;
            if (old)
                old->DecRefCount();
        }
    }
};

inline bool ResolveHandle_14000ac90(const unsigned *ahHandle, SmartPtr_14000ac90 &out) throw() {
    if (*ahHandle) {
        unsigned index = *ahHandle & 0x1fffff;
        unsigned age = *ahHandle & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
        out.Set(static_cast<TESObjectREFR *>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.p->m_uiRefCount >> 11) != index)
            out.Set(0);
    } else
        out.Set(0);
    return out.p != 0;
}

struct ObjectRefHandle {
    unsigned handle;
    const unsigned *Raw() const { return &handle; }
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle &rhs) : handle(rhs.handle) {}
};
class AIProcess {
  public:
    char processData[0xdf];
    unsigned char ucProcessLevel;
    ObjectRefHandle AIProcess_GetOccupiedFurniture() const throw();
};

extern unsigned AIProcess_GetOccupiedFurnitureMarkerID(AIProcess const *) throw();
enum QUICK_FURN_INIT { PositionFailed, PositionSucceeded, AwaitingFurniture };
class ActorState {
  public:
    struct Methods {
        void *stateMethods[36];
        unsigned (*DoGetSitSleepState)(ActorState *);
    };
    Methods *methods;
};
class Actor : public TESObjectREFR {
  public:
    char magicTarget[0x128 - sizeof(TESObjectREFR)];
    ActorState actorState;
    char actorData[0x300 - 0x130];
    AIProcess *pCurrentProcess;
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->ucProcessLevel : -1; }
    void StopInteractingQuick(bool, bool, bool) throw();
    bool CanFly() const throw();
    void ClearPath() throw();
    QUICK_FURN_INIT InitializeChairBedQuickPosition() throw();
};
class TaskQueueInterface {
  public:
    void QueueActorSetPosition(Actor *, TESObjectCELL *, const NiPoint3 &, float, bool, bool) throw();
    void QueueActorSetRotation(Actor &, const NiPoint3 &) throw();
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

// src: PC_PDB_2019 0x140d79810
QUICK_FURN_INIT Actor::InitializeChairBedQuickPosition() throw() {
    QUICK_FURN_INIT result = PositionFailed;
    if (GetProcessLevel() <= 1 && pCurrentProcess) {
        unsigned state = actorState.methods->DoGetSitSleepState(&actorState);
        if ((state >= 1 && state <= 3) || (state >= 5 && state <= 7)) {
            SmartPtr_14000ac90 spfurniture(pCurrentProcess->AIProcess_GetOccupiedFurniture().Raw());
            unsigned markerID = AIProcess_GetOccupiedFurnitureMarkerID(pCurrentProcess);
            TESObjectREFR *furniture = spfurniture.p;
            if (furniture) {
                TESFurniture *base = furniture->pObjectReference;
                if (furniture->Get3D()) {
                    if (base) {
                        const BSFurnitureMarker *marker = base->GetMarker(markerID);
                        if (marker) {
                            ClearPath();
                            NiTransform furnXForm;
                            furniture->GetTransform(furnXForm);
                            NiTransform markerXForm(marker->offset, marker->heading);
                            NiTransform startPointXForm = furnXForm * markerXForm;
                            float fangleX, fangleY, fangleZ;
                            startPointXForm.rotate.ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
                            TaskQueueInterface_pInstance->QueueActorSetPosition(this, pParentCell, startPointXForm.translate,
                                                                 fangleZ, false, true);
                            if (CanFly()) {
                                NiPoint3 rotation(fangleX, fangleY, fangleZ);
                                TaskQueueInterface_pInstance->QueueActorSetRotation(*this, rotation);
                            }
                            result = PositionSucceeded;
                        }
                    }
                } else if (furniture->IsPerch())
                    result = PositionSucceeded;
                else if (furniture->pParentCell && furniture->pParentCell->cCellState >= 2)
                    result = AwaitingFurniture;
            }
        } else
            StopInteractingQuick(true, true, true);
    }
    return result;
}
}   // namespace f4m_140d79810
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140d9ed40
// Actor::SetupDismembermentGoreTransform   actor.cpp:22925
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140d9ed50 {
#define NIPOINT3_SPECIAL_MEMBERS







class BGSBodyPart;

class NiNode;

class NiTimeController;

class NiExtraDataContainer;



// src: PC_PDB_2019 NiPoint4::NiPoint4Struct

struct NiPoint4Struct {

    float x;

    float y;

    float z;

    float w;

};



// src: PC_PDB_2019 NiPoint4 (16 bytes; 16-byte alignment: src: reasoned, the game moves it with movaps)

class __declspec(align(16)) NiPoint4 {

public:

    // src: PC_PDB_2019 NiPoint4::operator= (kept copy 0x140042b20); body from its disassembly

    NiPoint4& operator=(const NiPoint4& kPt) {

        Set(kPt.v.x, kPt.v.y, kPt.v.z, kPt.v.w);

        return *this;

    }



    // src: reasoned (sets the four components; the kept copy of operator= reads all four before it writes)

    void Set(float fX, float fY, float fZ, float fW) {

        v.x = fX;

        v.y = fY;

        v.z = fZ;

        v.w = fW;

    }



    union {

        NiPoint4Struct v;   // 0x0

        float m_pt[4];   // 0x0

    };

};



// src: PC_PDB_2019 NiMatrix3

class NiMatrix3 {

public:

    NiPoint4 m_pEntry[3];   // 0x0

};



// src: PC_PDB_2019 NiTransform

class NiTransform {

public:

    NiTransform operator*(const NiTransform& kXform) const;   // src: PC_PDB_2019 (map 0x1401a0d00)



    NiMatrix3 m_Rotate;   // 0x0

    NiPoint3 m_Translate;   // 0x30

    float m_fScale;   // 0x3c

};



// src: PC_PDB_2019 NiPointer<NiTimeController>

template <class T>

class NiPointer {

public:

    T* m_pObject;   // 0x0

};



// src: PC_PDB_2019 NiObject (NiRefObject base, no fields)

// src: PC_PDB_2019 NiObjectNET

class NiObjectNET : public NiObject {

public:

    BSFixedString m_kName;   // 0x10

    NiPointer<NiTimeController> m_spControllers;   // 0x18

    NiExtraDataContainer* pExtra;   // 0x20

};



// src: PC_PDB_2019 NiAVObject (fields up to the last one used)

class NiAVObject : public NiObjectNET {

public:

    NiNode* m_pkParent;   // 0x28

    NiTransform m_kLocal;   // 0x30

    NiTransform m_kWorld;   // 0x70

};



// src: PC_PDB_2019 Actor (method only; Actor.h is flag-only)

class Actor {

public:

    void SetupDismembermentGoreTransform(const BGSBodyPart& arBodyPart, const NiAVObject& arGoreObject, float afCutXOffset, NiTransform& arTransform);

};



extern const NiMatrix3 NiMatrix3_IDENTITY;   // identity rotation the game copies (no name in the map)



// src: PC_PDB_2019 0x140d9ed50

void Actor::SetupDismembermentGoreTransform(const BGSBodyPart& arBodyPart, const NiAVObject& arGoreObject, float afCutXOffset, NiTransform& arTransform) {

    NiTransform offset;
    offset.m_Translate.x = afCutXOffset;
    offset.m_Translate.y = 0.0f;
    offset.m_Translate.z = 0.0f;
    offset.m_Rotate = NiMatrix3_IDENTITY;   // NiMatrix3::IDENTITY
    offset.m_fScale = 1.0f;

    arTransform = arGoreObject.m_kWorld * offset;

}
}   // namespace f4m_140d9ed50
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
