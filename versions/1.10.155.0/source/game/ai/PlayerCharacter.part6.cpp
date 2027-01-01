#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Actor.h"
#include "NiTransform.h"
#include <xmmintrin.h>

// @f4 0x140e96f60
// PLAYER_TARGET_LOC::SaveData   playercharacter.cpp:16767
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140e96f70 {
// PLAYER_TARGET_LOC::SaveData: writes where the player is being sent (world, position, rotation, references, options) to a save.
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (TESForm, the base of every game object)
class TESForm
{
public:
    char cFormData[0x20];
};
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR: a handle-reachable reference, its BSHandleRefObject at 0x20)
class TESObjectREFR : public TESForm
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    // Appends a value straight into the buffer, growing it first when the value would not fit.
    template <class T>
    __forceinline void SaveData(T aValue)
    {
        if (!SwapsBytes())
        {
            const unsigned int uiNewPosition = uiPosition + sizeof(T);
            if (uiNewPosition > uiCapacity)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<T*>(&pData[uiPosition]) = aValue;
            uiPosition = uiNewPosition;
        }
    }

    // Always false on this platform, so the test folds away. Inferred from the game's stack layout: every function that
    // writes through this template keeps the buffer parameter's home slot out of its locals, which MSVC 2012 does when
    // the parameter's inlined uses sit behind a condition.
    static bool SwapsBytes() { return false; }

    void SaveFormID(const TESForm* apForm, unsigned int auiFlags) throw();

    // Saves the form ID of the reference a handle points to (zero when it is gone).
    __forceinline void SaveFormID(BSPointerHandle<TESObjectREFR> ahRef, unsigned int auiFlags)
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
        SaveFormID(spRef, auiFlags);
    }

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer: the form header at 0x18, the form being saved at 0x28)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class TESWorldSpace;
class TESObjectCELL;
class DoorTeleportData;

// src: PC_PDB_2019 (PLAYER_TARGET_LOC, 96 bytes: where a door, fast travel or a script sends the player)
struct PLAYER_TARGET_LOC
{
    void SaveData(BGSSaveFormBuffer* apSaveGameBuffer) const;

    const TESForm* pWorld;                                 // 0x00 (TESWorldSpace)
    TESObjectCELL* pInterior;                              // 0x08
    DoorTeleportData* pTransitionTel;                      // 0x10
    NiPoint3 Location;                                     // 0x18
    NiPoint3 Angle;                                        // 0x24
    TESObjectREFR* pWalkThroughDoor;                       // 0x30
    void (*pfnArrivalFunc)(void*);                         // 0x38
    __int64 iArrivalFuncData;                              // 0x40
    BSPointerHandle<TESObjectREFR> hFurnitureRef;          // 0x48
    BSPointerHandle<TESObjectREFR> hFastTravelMarker;      // 0x4c
    float fFastTravelDist;                                 // 0x50
    bool bResetWeather;                                    // 0x54
    bool bAllowAutoSave;                                   // 0x55
    bool bPreventLoadMenu;                                 // 0x56
    bool bSkyTransition;                                   // 0x57
    bool bIsValid;                                         // 0x58
};

// src: PC_PDB_2019 0x140e96f70
void PLAYER_TARGET_LOC::SaveData(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveData(bIsValid);
    if (bIsValid)
    {
        apSaveGameBuffer->SaveFormID(pWorld, 0);
        apSaveGameBuffer->SaveData(Location);
        apSaveGameBuffer->SaveData(Angle);
        apSaveGameBuffer->SaveFormID(hFurnitureRef, 0);
        apSaveGameBuffer->SaveFormID(hFastTravelMarker, 0);
        apSaveGameBuffer->SaveData(bResetWeather);
        apSaveGameBuffer->SaveData(bAllowAutoSave);
        apSaveGameBuffer->SaveData(bPreventLoadMenu);
        apSaveGameBuffer->SaveData(bSkyTransition);
    }
}
}   // namespace f4m_140e96f70
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140ea5cb0
// PlayerCharacter::UpdateScenegraph   playercharacter.cpp:6746
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140ea5cc0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class PlayerCamera;
// The camera call passes the offset by reference immediately after the camera pointer.
extern void PlayerCamera_Get3rdPersonRootOffset(PlayerCamera *self, NiPoint3 &arOffset);
extern PlayerCamera *DAT_1458ceb28;
extern __declspec(thread) unsigned etMemContextS;
class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData(float time) : fTime(time), pCamera(0), Flags(0x101), RenderObjects(0), FadeNodeDepth(0) {}
};

static inline void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
  dest.m_pt[0] = src.m_pt[0];
  dest.m_pt[1] = src.m_pt[1];
  dest.m_pt[2] = src.m_pt[2];
  dest.m_pt[3] = src.m_pt[3];
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
  for (int i = 0; i < 3; ++i)
    copyRow(dest.m_pEntry[i], src.m_pEntry[i]);
}

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual void *IsFadeNode();
  virtual NiNode *IsNode();
  char objectData[0x28 - 8];
  NiNode *m_pkParent;
  NiTransform m_kLocal;
  void SetLocalTransform(const NiTransform &transform) {
    copyRotation(m_kLocal.m_Rotate, transform.m_Rotate);
    m_kLocal.m_Translate = transform.m_Translate;
    m_kLocal.m_fScale = transform.m_fScale;
  }
  void Update(NiUpdateData &arData);
  char worldState[0xb0];
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};
template <class T> struct NiTObjectArray {
  virtual ~NiTObjectArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject>> m_children;
  NiAVObject *GetAt(unsigned i) const {
    return m_children.m_usSize > i ? m_children.m_pBase[i].m_pObject : 0;
  }
};

class BSSceneGraph : public NiNode {
public:
  NiPointer<NiCamera> spCamera;
};
extern NiPointer<BSSceneGraph> Main_spWorldRoot;
extern float fCellAppTime, DAT_145b5b6d0;
extern bool Actor_ShouldBeRagdolled(const Actor *self);
namespace FootIKUtils {
bool ApplyFootIKErrorFeedback(Actor &arActor);
}
extern NiCamera *DrawWorld_Q1stPersonCamera();
class BSAudioManager {
public:
  void SetLocationOverride(const NiAVObject *apAVObj, const NiPoint3A &arLoc);
};
class BSAudio : public BSAudioManager {};
extern BSAudio &BSAudioManager_QInstance();

static __forceinline void UpdateRoot(NiAVObject *root, NiCamera *camera) {
  unsigned previous = etMemContextS;
  etMemContextS = 102;
  NiUpdateData update(fCellAppTime);
  update.pCamera = camera;
  root->Update(update);
  etMemContextS = previous;
}

class PlayerCharacter;
struct PlayerMethods {
  void *beforeUpdate[108];
  void (*updateAnimation)(PlayerCharacter *, float);
  void *referenceMethods[30];
  NiAVObject *(*Get3D)(PlayerCharacter *, bool);
  void *actorMethods[158];
  void (*updateRoot)(PlayerCharacter *);
};
// The movement query returns a full integer at slot 36.
struct StateMethods {
  void *movementMethods[36];
  unsigned (*GetSitSleepState)(const ActorState &);
};
// The state call adjusts the player address unconditionally across the first two bases.
struct ActorBases {
  TESObjectREFR reference;
  MagicTarget magic;
  ActorState state;
};
class PlayerCharacter : public Actor {
public:
  const PlayerMethods *methods() const { return *reinterpret_cast<const PlayerMethods *const *>(this); }
  void UpdateScenegraph();
};

// src: PC_PDB_2019 0x140ea5cc0
void PlayerCharacter::UpdateScenegraph() {
  const ActorState &state = reinterpret_cast<const ActorBases *>(this)->state;
  const StateMethods *movement = *reinterpret_cast<const StateMethods *const *>(&state);
  if (movement->GetSitSleepState(state) == 0 && !Actor_ShouldBeRagdolled(this))
    FootIKUtils::ApplyFootIKErrorFeedback(*this);
  methods()->updateRoot(this);
  NiAVObject *root = methods()->Get3D(this, false);
  if (root) {
    NiPoint3 rootOffset;
    PlayerCamera_Get3rdPersonRootOffset(DAT_1458ceb28, rootOffset);
    NiTransform localTrans;
    struct PackedTransform {
      __m128 row[4];
    } rows;
    rows.row[0] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[0].m_pt);
    rows.row[1] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[1].m_pt);
    rows.row[2] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[2].m_pt);
    // Q14: Initialize scale between the basis and translation loads.
    localTrans.m_fScale = 1.0f;
    rows.row[3] = _mm_load_ps(&root->m_kLocal.m_Translate.x);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[0].m_pt, rows.row[0]);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[1].m_pt, rows.row[1]);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[2].m_pt, rows.row[2]);
    _mm_store_ps(&localTrans.m_Translate.x, rows.row[3]);
    rootOffset = localTrans.m_Rotate * rootOffset;
    localTrans.m_Translate.x += rootOffset.x;
    localTrans.m_Translate.y += rootOffset.y;
    localTrans.m_Translate.z += rootOffset.z;
    root->SetLocalTransform(localTrans);
    UpdateRoot(root, Main_spWorldRoot->spCamera);
    localTrans.m_Translate.x -= rootOffset.x;
    localTrans.m_Translate.y -= rootOffset.y;
    localTrans.m_Translate.z -= rootOffset.z;
    root->SetLocalTransform(localTrans);
  }
  root = methods()->Get3D(this, true);
  if (root)
    UpdateRoot(root, DrawWorld_Q1stPersonCamera());
  methods()->updateAnimation(this, DAT_145b5b6d0);
  if (root) {
    NiAVObject *child = 0;
    NiNode *node = root->IsNode();
    if (node)
      child = node->GetAt(0);
    BSAudioManager_QInstance().SetLocationOverride(root, data.Location);
    BSAudioManager_QInstance().SetLocationOverride(child ? child : root, data.Location);
  }
}
}   // namespace f4m_140ea5cc0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
