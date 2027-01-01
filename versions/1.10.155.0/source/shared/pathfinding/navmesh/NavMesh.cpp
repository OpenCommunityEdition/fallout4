#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stddef.h>

// @f4 0x14073d9c0
// NavMesh::NavMesh   navmesh.cpp:111
namespace f4m_14073d9d0 {
extern "C" void TESForm_ctor(void* self);
extern "C" void BSNavmesh_ctor(void* self);
extern "C" void* DAT_142c85ec0;
extern "C" void* DAT_142cfe548;
extern "C" void* DAT_142cfe7c0;
extern "C" void* DAT_142cfe7d8;

struct NavMesh_14073d9d0 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    void* vtable20;
    void* vtable28;
};

extern "C" NavMesh_14073d9d0* NavMesh_ctor(NavMesh_14073d9d0* self)
{
    TESForm_ctor(self);
    self->vtable20 = &DAT_142c85ec0;
    BSNavmesh_ctor(&self->vtable28);
    self->vtable = &DAT_142cfe548;
    self->unk1a = 0x4c;
    self->vtable20 = &DAT_142cfe7c0;
    self->vtable28 = &DAT_142cfe7d8;
    return self;
}
}   // namespace f4m_14073d9d0

// @f4 0x14073da20
// NavMesh::~NavMesh   navmesh.cpp:118
namespace f4m_14073da30 {
extern "C" void BSNavmeshInfo_SetNavMesh(void* self, uint32_t a);
extern "C" void BSNavmesh_dtor(void* self);
extern "C" void TESForm_dtor(void* self);
extern "C" void* DAT_142cfe548;
extern "C" void* DAT_142cfe7c0;
extern "C" void* DAT_142cfe7d8;
extern "C" void* DAT_142c85ec0;

struct NavMesh_14073da30 {
    void* vtable;
    uint8_t unk08[0x18];
    void* vtable20;
    uint8_t unk28[0x1e8];
    void* unk210;
};

extern "C" void NavMesh_dtor(NavMesh_14073da30* self)
{
    self->vtable = &DAT_142cfe548;
    void* rdi = reinterpret_cast<uint8_t*>(self) + 0x28;
    self->vtable20 = &DAT_142cfe7c0;
    void* rcx = self->unk210;
    *reinterpret_cast<void**>(rdi) = &DAT_142cfe7d8;
    if (rcx != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 0x40) == rdi) {
        BSNavmeshInfo_SetNavMesh(rcx, 0);
    }
    BSNavmesh_dtor(rdi);
    self->vtable20 = &DAT_142c85ec0;
    TESForm_dtor(self);
}
}   // namespace f4m_14073da30

// @f4 0x14073daa0
// NavMesh::GetParentCell   navmesh.cpp:141
namespace f4m_14073dab0 {
struct Object;

struct Member208_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x208];
	Member208_Object k208;
};

extern unsigned __int64 DAT_1458cd038;
void Pathing_GetCell(unsigned __int64, void*);

void NavMesh_GetParentCell(Object* apThis)
{
	Pathing_GetCell(DAT_1458cd038, &apThis->k208);
}
}   // namespace f4m_14073dab0

// @f4 0x14073dac0
// NavMesh::GetSaveParentCell   navmesh.cpp:165
namespace f4m_14073dad0 {
struct Object;

struct Member1e8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1e8];
	Member1e8_Object k1e8;
};

extern unsigned __int64 DAT_1458cd038;
void Pathing_GetCell(unsigned __int64, void*);

void NavMesh_GetSaveParentCell(Object* apThis)
{
	Pathing_GetCell(DAT_1458cd038, &apThis->k1e8);
}
}   // namespace f4m_14073dad0

// @f4 0x14073dae0
// NavMesh::GetParentSpace   navmesh.cpp:174
namespace f4m_14073daf0 {
uint64_t Pathing_GetCell(uint64_t, uint64_t);

extern uint64_t DAT_1458cd038;

uint64_t NavMesh_GetParentSpace(uint64_t arg1)
{
    const uint64_t value131 = DAT_1458cd038;
    const uint64_t callResult231 = Pathing_GetCell(value131, arg1 + 0x208);
    if (!(callResult231 == 0)) {
        const uint64_t value331 = DAT_1458cd038;
        const uint64_t callResult431 = Pathing_GetCell(value331, arg1 + 0x208);
        const uint8_t value481 = *reinterpret_cast<const uint8_t*>(callResult431 + 0x40);
        if ((!((value481 & 1) != 0)) && (!((*reinterpret_cast<const uint64_t*>(callResult431 + 0xc8)) == 0))) {
            const uint64_t value641 = DAT_1458cd038;
            const uint64_t callResult741 = Pathing_GetCell(value641, arg1 + 0x208);
            const uint8_t value791 = *reinterpret_cast<const uint8_t*>(callResult741 + 0x40);
            if (!((value791 & 1) != 0)) {
                const uint64_t value851 = *reinterpret_cast<const uint64_t*>(callResult741 + 0xc8);
                return value851;
            } else {
                return static_cast<uint64_t>(0);
            }
        } else {
            const uint64_t value981 = DAT_1458cd038;
            return Pathing_GetCell(value981, arg1 + 0x208);
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_14073daf0

// @f4 0x14073db70
// NavMesh::QNavmeshID   navmesh.cpp:188
namespace f4m_14073db80 {
// Stand-in for the 0x14 bytes of object state that precede the field handed in.
struct NavMeshTrailingField {
    int unk00;
};

int NavMesh_QNavmeshID(int* field)
{
    return field[-5];
}
}   // namespace f4m_14073db80

// @f4 0x14073db80
// NavMesh::CanChangeNavmesh   navmesh.cpp:194
namespace f4m_14073db90 {
// Always true (a trivial override).
bool NavMesh_CanChangeNavmesh()
{
    return true;
}
}   // namespace f4m_14073db90

// @f4 0x14073db90
// NavMesh::OnNavmeshChanged   navmesh.cpp:203
namespace f4m_14073dba0 {
// Reasoned: calls virtual 0x148 with true.
class FUN_14073dba0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();    virtual void Set(bool value); // 0x148

    void NavMesh_OnNavmeshChanged();
};

void FUN_14073dba0_Object::NavMesh_OnNavmeshChanged()
{
    Set(true);
}
}   // namespace f4m_14073dba0

// @f4 0x14073dbb0
// NavMesh::OnNavmeshErrorDetected   navmesh.cpp:208
namespace f4m_14073dbc0 {
// Does nothing (an empty override or callback).
void NavMesh_OnNavmeshErrorDetected()
{
}
}   // namespace f4m_14073dbc0

// @f4 0x14073dbc0
// NavMesh::ClearNavMesh   navmesh.cpp:216
namespace f4m_14073dbd0 {
extern "C" void BSNavmesh_DoClearNavMesh(void* self);
extern "C" void* TES_GetNavMeshInfoMap(void* self);
extern "C" void NavMeshInfoMap_DeleteNavMeshInfo(void* self, uint32_t id);
extern "C" void* tes_f;

struct Cls_14073dbd0 {
    uint8_t unk00[0x28];
    void* vtable28;
    uint8_t unk30[0x1e0];
    void* ptr210;
};

extern "C" void NavMesh_ClearNavMesh(Cls_14073dbd0* self)
{
    BSNavmesh_DoClearNavMesh(&self->unk00[0x28]);
    if (self->ptr210 != nullptr) {
        void* vtbl = self->vtable28;
        uint32_t id = reinterpret_cast<uint32_t(__fastcall*)(void*)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 8))(&self->unk00[0x28]);
        void* obj = TES_GetNavMeshInfoMap(tes_f);
        NavMeshInfoMap_DeleteNavMeshInfo(obj, id);
        self->ptr210 = nullptr;
    }
}
}   // namespace f4m_14073dbd0

// @f4 0x14073e220
// NavMesh::DeleteDoorPortalFromTriangle   navmesh.cpp:583
namespace f4m_14073e230 {
// Does nothing (an empty override or callback).
void NavMesh_DeleteDoorPortalFromTriangle()
{
}
}   // namespace f4m_14073e230

// @f4 0x14073e230
// NavMesh::DeleteDoorPortalFromTriangle   navmesh.cpp:490
namespace f4m_14073e240 {
extern "C" int BSNavmesh_GetDoorPortalArrayIndex(void* self, uint16_t key);
extern "C" void NavMesh_DeleteDoorPortalFromArray(void* self, int index);

struct Cls_14073e240 {
    uint8_t unk00[0x28];
    uint8_t unk28[0x28];
    void* unk50;
};

extern "C" void NavMesh_DeleteDoorPortalFromTriangle_2(Cls_14073e240* self, uint16_t key)
{
    int idx = BSNavmesh_GetDoorPortalArrayIndex(&self->unk28, key);
    while (idx != -1) {
        NavMesh_DeleteDoorPortalFromArray(self, idx);
        idx = BSNavmesh_GetDoorPortalArrayIndex(&self->unk28, key);
    }
    uint64_t off = (uint64_t)key + (uint64_t)key * 2;
    uint8_t* base = static_cast<uint8_t*>(self->unk50);
    *reinterpret_cast<uint32_t*>(base + off * 8 + 0x10) &= 0xfffffbffU;
}
}   // namespace f4m_14073e240

// @f4 0x14073e3d0
// NavMesh::SetNavMeshInfo   navmesh.cpp:3021
namespace f4m_14073e3e0 {
struct Obj {
    char m_pad_0x0[0x210];
    void* m_value;
};

void NavMesh_SetNavMeshInfo(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14073e3e0

// @f4 0x14073e8c0
// NavMesh::CreateDoorConnectionsFromNavmesh   navmesh.cpp:636
namespace f4m_14073e8d0 {
// addr: 0x14073e8d0
// src: PC_PDB_2019 0x14073e8d0
// src: public symbol name, PC_PDB_2019 0x14073e8d0

// ExtraNavMeshPortal vftable
extern void* DAT_142c524e8[];

// BSPointerHandle<TESObjectREFR>
struct BSPointerHandle_14073e8d0
{
    uint32_t handle;
    BSPointerHandle_14073e8d0() : handle(0) {}
    BSPointerHandle_14073e8d0(const BSPointerHandle_14073e8d0& other) : handle(other.handle) {}
    const uint32_t* get() const { return &handle; }
};

// PathingDoor
struct PathingDoor_14073e8d0
{
    // QDoor
    BSPointerHandle_14073e8d0 PathingDoor_QDoor() const throw();
};

// BSHandleRefObject
struct BSHandleRefObject_14073e8d0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

struct ExtraNavMeshPortal_14073e8d0;

// ExtraDataList
struct ExtraDataList_14073e8d0
{
    // SetNavMeshPortal
    void ExtraDataList_SetNavMeshPortal(ExtraNavMeshPortal_14073e8d0* apPortal) throw();
};

// TESObjectREFR
struct TESObjectREFR_14073e8d0
{
    char pad000[0x20];
    BSHandleRefObject_14073e8d0 handleRefObject;
    char pad030[0xd0];
    ExtraDataList_14073e8d0* pExtraList;
};

// NiPointer<TESObjectREFR>
struct NiPointer_14073e8d0
{
    TESObjectREFR_14073e8d0* m_pObject;
};

// LookupREFRByHandle
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, NiPointer_14073e8d0& out) throw();

inline TESObjectREFR_14073e8d0* LookupDoor_14073e8d0(const uint32_t* handle)
{
    NiPointer_14073e8d0 spdoor;
    spdoor.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, spdoor);
    return spdoor.m_pObject;
}

// NavMesh door entry
struct NavMeshDoor_14073e8d0
{
    PathingDoor_14073e8d0* pDoor;
    uint16_t usPortalId;
};

// NavMesh
struct NavMesh_14073e8d0
{
    char pad000[0x80];
    NavMeshDoor_14073e8d0* pDoors;
    char pad088[8];
    uint32_t uiDoorCount;

    // CreateDoorConnectionsFromNavmesh
    void NavMesh_CreateDoorConnectionsFromNavmesh();
};

// NavMeshPortal
struct NavMeshPortal_14073e8d0
{
    NavMesh_14073e8d0* pMesh;
    uint16_t usPortalId;
};

// BSExtraData
struct BSExtraData_14073e8d0
{
    void* vftable;
    BSExtraData_14073e8d0* pNext;
    uint16_t usFlags;
    uint8_t ucType;

    BSExtraData_14073e8d0(uint8_t type) : pNext(0), usFlags(0), ucType(type) {}
};

// ExtraNavMeshPortal
struct ExtraNavMeshPortal_14073e8d0 : BSExtraData_14073e8d0
{
    NavMeshPortal_14073e8d0 portal;

    ExtraNavMeshPortal_14073e8d0(NavMesh_14073e8d0* apMesh, uint16_t usId)
        : BSExtraData_14073e8d0(0x57)
    {
        vftable = DAT_142c524e8;
        portal.pMesh = apMesh;
        portal.usPortalId = usId;
    }
};

void NavMesh_14073e8d0::NavMesh_CreateDoorConnectionsFromNavmesh()
{
    const uint32_t count = uiDoorCount;
    for (uint32_t i = 0; i < count; ++i) {
        NavMeshDoor_14073e8d0& door = pDoors[i];
        TESObjectREFR_14073e8d0* refr = LookupDoor_14073e8d0(door.pDoor->PathingDoor_QDoor().get());
        if (!refr)
            continue;
        ExtraNavMeshPortal_14073e8d0 extraPortal(this, door.usPortalId);
        refr->pExtraList->ExtraDataList_SetNavMeshPortal(&extraPortal);
        BSHandleRefObject_14073e8d0* ref = &refr->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14073e8d0

// @f4 0x14073e9d0
// NavMesh::LinkSingleTriangle   navmesh.cpp:881
namespace f4m_14073e9e0 {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;

  bool IsEdgeExtraInfo(int aiEdge) const { return (TriangleFlags & (1 << aiEdge)) != 0; }
  void SetTriangle(int aiEdge, unsigned short ausTriangle) {
    TriangleFlags &= ~(1 << aiEdge);
    Triangles[aiEdge] = ausTriangle;
  }
};

class NavMesh {
public:
  char pad00[0x50];
  BSTArray<BSNavmeshTriangle> Triangles;

  BSNavmeshTriangle &GetTriangle(unsigned short ausTriIndex) { return Triangles[ausTriIndex]; }
  void LinkSingleTriangle(unsigned short aiTriIndex);
};

// src: PC_PDB_2019 0x14073e9e0
void NavMesh::LinkSingleTriangle(unsigned short aiTriIndex) {
  if (aiTriIndex == 0xffff)
    return;
  BSNavmeshTriangle &tri = GetTriangle(aiTriIndex);
  for (int i = 0; i < 3; ++i) {
    if (!tri.IsEdgeExtraInfo(i))
      tri.SetTriangle(i, 0xffff);
  }
  for (int edge = 0; edge < 3; ++edge) {
    unsigned int nextEdge = edge + 1 == 3 ? 0 : edge + 1;
    for (unsigned int j = 0; j < Triangles.size; ++j) {
      if (j == aiTriIndex)
        continue;
      BSNavmeshTriangle &other = GetTriangle(j);
      for (unsigned int k = 0; k < 3; ++k) {
        unsigned int nextK = k + 1;
        if (nextK == 3)
          nextK = 0;
        if (tri.Vertices[edge] == other.Vertices[nextK] && tri.Vertices[nextEdge] == other.Vertices[k]) {
          tri.SetTriangle(edge, j);
          other.SetTriangle(k, aiTriIndex);
        }
      }
    }
  }
}
}   // namespace f4m_14073e9e0

// @f4 0x14073eba0
// NavMesh::TryFixPortalEdgeIndices   navmesh.cpp:3224
namespace f4m_14073ebb0 {
namespace Navigation {

struct BSNavmeshTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
  bool external(int edge) const { return (flags & (1u << edge)) != 0; }
};
struct Portal {
  unsigned type, meshID;
  unsigned short triangle;
  unsigned char edge;
};
template <class T> struct MeshArray : BSTArray<T, BSTArrayHeapAllocator> {
  T *entries() const { return static_cast<T *>(data); }
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const;
  unsigned refCount;
  MeshArray<NiPoint3> vertices;
  MeshArray<BSNavmeshTriangle> triangles;
  MeshArray<Portal> portals;
};
class BSNavmeshInfo;
extern bool BSNavmeshInfo_GetNavMesh(BSNavmeshInfo const *self, BSNavmesh *&aReturnNavMeshPtr);
struct BSNavmeshInfoMap {
  virtual ~BSNavmeshInfoMap();
  virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned);
  virtual BSNavmeshInfo *GetNavmeshInfo(unsigned);
};
extern BSNavmeshInfoMap *DAT_145a05f90;
struct TESChildCell {
  virtual ~TESChildCell();
};
struct NavMesh : TESForm, TESChildCell, BSNavmesh {
  bool NavMesh_TryFixPortalEdgeIndices();
  __forceinline void RepairPortal(Portal *portal, unsigned short triangleIndex, int side,
                                  bool &valid) {
    BSNavmeshInfo *info = DAT_145a05f90->GetNavmeshInfo(portal->meshID);
    if (info) {
      BSNavmesh *other = 0;
      if (BSNavmeshInfo_GetNavMesh(info, other)) {
        if (portal->triangle < other->triangles.size) {
          RepairReturnLink(other, portal, triangleIndex, side, valid);
        } else {
          valid = false;
        }
      } else
        valid = false;
    } else
      valid = false;
  }
  __forceinline void RepairReturnLink(BSNavmesh *&other, Portal *portal,
                                      unsigned short triangleIndex, int side, bool &valid) {
    bool missingForward = true, missingReturn = true;
    BSNavmeshTriangle &adjacent = other->triangles.entries()[portal->triangle];
    for (int reverse = 0; static_cast<unsigned>(reverse) < 3; ++reverse) {
      if (!adjacent.external(reverse))
        continue;
      unsigned short backIndex = adjacent.neighbors[reverse];
      if (backIndex < other->portals.size) {
        Portal *back = &other->portals.entries()[backIndex];
        if (!back) {
          valid = false;
          continue;
        }
        if (back->meshID == QNavmeshID() && back->triangle == triangleIndex) {
          if (portal->edge == reverse)
            missingForward = false;
          else {
            portal->edge = static_cast<unsigned char>(reverse);
            missingForward = false;
          }
          if (back->edge == side)
            missingReturn = false;
          else {
            back->edge = static_cast<unsigned char>(side);
            missingReturn = false;
          }
        }
      } else
        valid = false;
    }
    if (missingForward || missingReturn)
      valid = false;
  }
};
// Repairs both directions of each external triangle connection.
bool NavMesh::NavMesh_TryFixPortalEdgeIndices() {
  bool valid = true;
  int count = static_cast<unsigned short>(triangles.size);
  for (unsigned short triangleIndex = 0; triangleIndex < count; ++triangleIndex) {
    BSNavmeshTriangle &triangle = triangles.entries()[triangleIndex];
    for (int side = 0; side < 3; ++side) {
      if (!triangle.external(side))
        continue;
      unsigned short portalIndex = triangle.neighbors[side];
      if (portalIndex < portals.size) {
        Portal *portal = &portals.entries()[portalIndex];
        if (portal) {
          if (!portal->meshID || portal->meshID == ~0u) {
            valid = false;
            continue;
          }
          RepairPortal(portal, triangleIndex, side, valid);
        } else
          valid = false;
      } else
        valid = false;
    }
  }
  return valid;
}
} // namespace Navigation
}   // namespace f4m_14073ebb0

// @f4 0x14073f0d0
// NavMesh::FixPortalsFromNavMeshDeletion   navmesh.cpp:1610
namespace f4m_14073f0e0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 BSNavmesh_QNavmeshInfo(unsigned __int64);
void NavMesh_FixPortalsFromNavMeshDeletion(unsigned __int64);

void NavMesh_FixPortalsFromNavMeshDeletion_2(Object* apThis)
{
	unsigned __int64 r0 = BSNavmesh_QNavmeshInfo(apThis->u0 + 0x28);
	NavMesh_FixPortalsFromNavMeshDeletion(r0);
}
}   // namespace f4m_14073f0e0

// @f4 0x14073f100
// NavMesh::FixPortalsFromNavMeshDeletion   navmesh.cpp:1618
namespace f4m_14073f110 {
class NavMeshInfo;
class BSNavmeshInfo;
class TESFile;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

// src: RTTI and partial virtual interface inferred from form operations.
class TESForm {
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(TESForm*);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool, void*);
    virtual bool AddChange(int);
    virtual void RemoveChange(int);
    virtual bool CheckSaveGame(void*);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl();
    virtual void GetRevertBuffer() const;
    virtual void GetGameType() const;
    virtual void GetFormType() const;
    virtual void GetFormDetailedString(char*, uint32_t) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable() const;
    virtual bool IsHeadingMarker() const;
    virtual bool GetDangerous() const;
    virtual bool GetObstacle() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetKnown(bool);
    virtual void SetRandomAnim(bool);
    virtual void SetPlayable(bool);
    virtual void SetDangerous(bool);
    virtual void SetObstacle(bool);
    virtual void SetOnLocalMap(bool);
    virtual void SetDelete(bool);
    virtual bool GetAltered() const;
    virtual bool GetDeleted() const;
    virtual void UnidentifiedFormOperation();
    virtual void SetAltered(bool);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint32_t editorFormFlags;
};

// src: class layout in the symbols of the development build.
class TESChildCell {
public:
    virtual void* GetParentCell() const;
};

// src: reasoned from the element stride and destination mesh ID.
struct BSNavmeshExtraEdgeInfo {
    uint16_t triangleIndex;
    uint16_t edgeIndex;
    uint32_t meshID;
    uint16_t targetTriangleIndex;
    uint16_t flags;
};

// src: RTTI and the extra edge array accessed by portal maintenance.
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    volatile long refCount;
    BSTArrayHeapAllocator vertices;
    BSTArrayBase vertexCount;
    BSTArrayHeapAllocator triangles;
    BSTArrayBase triangleCount;
    BSTArrayHeapAllocator extraEdgeInfo;
    BSTArrayBase extraEdgeInfoCount;

    void DeleteExtraEdgeInfo(uint16_t index);
};

// src: PC_PDB_2019 0x14073f110
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    static void FixPortalsFromNavMeshDeletion(NavMeshInfo* apNavmeshInfo);
};

// src: development symbols and the two kinds of adjacency storage.
class BSNavmeshInfo {
public:
    uint32_t meshID;
    uint32_t flags;
    uint32_t parentID;
    uint32_t cellID;
    uint32_t location;
    uint32_t pathingFlags;
    uint32_t* staticAdjacentMeshes;
    BSTArrayHeapAllocator dynamicAdjacentMeshes;
    BSTArrayBase dynamicAdjacentMeshCount;
    uint32_t precomputedPathFlags;
    uint16_t islandCount;
    uint16_t staticAdjacentMeshCount;
    BSNavmesh* navmesh;

    uint16_t GetAdjacentMeshCount() const
    {
        return static_cast<uint16_t>(staticAdjacentMeshCount + dynamicAdjacentMeshCount.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t index) const
    {
        uint32_t meshID = 0;
        if (index < staticAdjacentMeshCount) {
            if (staticAdjacentMeshes)
                meshID = staticAdjacentMeshes[index];
        } else {
            index -= staticAdjacentMeshCount;
            if (index < dynamicAdjacentMeshCount.size)
                meshID = static_cast<uint32_t*>(dynamicAdjacentMeshes.data)[index];
        }
        return meshID;
    }

    void RemoveAdjacentMeshByIndex(uint16_t index);
};

// src: PC_PDB_2019 0x14073f110
class NavMeshInfo : public BSNavmeshInfo {};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

// src: the connected info array uses the shared heap allocator and count.
class ConnectedNavmeshInfos : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    BSNavmeshInfo* operator[](uint32_t index) const
    {
        return static_cast<BSNavmeshInfo**>(data)[index];
    }
};

// src: RTTI and the map's virtual lookup and collection operations.
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(uint32_t meshID);
    virtual BSNavmeshInfo* GetNavMeshInfo(uint32_t meshID);
    virtual void GetAllNavMeshInfo(ConnectedNavmeshInfos* infos);
};

// src: RTTI for the two bases.
class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {};

// src: development symbols for the map and form lookups.
class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

class Pathing {
public:
    TESForm* GetFormByNumericID(uint32_t meshID) const;
};

extern TES* tes_f;
extern Pathing* DAT_1458cd038;
extern BSNavmeshInfoMap* DAT_145a05f90;

// src: intrusive ownership inferred from the reference count operations.
template <class T>
class NavmeshPtr {
public:
    explicit NavmeshPtr(BSNavmesh* base) : pointer(nullptr)
    {
        if (base) {
            T* ptr = static_cast<T*>(base);
            if (ptr) {
                _InterlockedIncrement(&ptr->refCount);
                pointer = ptr;
            }
        }
    }

    void Release()
    {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }

    NavmeshPtr& operator=(T* ptr)
    {
        if (ptr != pointer) {
            T* previous = pointer;
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            pointer = ptr;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                delete previous;
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x14073f110
void NavMesh::FixPortalsFromNavMeshDeletion(NavMeshInfo* apNavmeshInfo)
{
    if (!apNavmeshInfo)
        return;

    ConnectedNavmeshInfos connectedInfosA;
    connectedInfosA.Initialize();
    tes_f->GetNavMeshInfoMap()->GetAllNavMeshInfo(&connectedInfosA);

    for (uint32_t infoIndex = 0; infoIndex < connectedInfosA.size; ++infoIndex) {
        BSNavmeshInfo* adjacentInfo = connectedInfosA[infoIndex];
        uint16_t adjacentIndex = 0;
        while (adjacentIndex < adjacentInfo->GetAdjacentMeshCount()) {
            BSNavmeshInfoMap* infoMap = DAT_145a05f90;
            uint32_t adjacentID = adjacentInfo->GetAdjacentMeshID(adjacentIndex);
            if (infoMap->GetNavMeshInfo(adjacentID) == apNavmeshInfo) {
                NavmeshPtr<NavMesh> adjacentMesh(adjacentInfo->navmesh);
                if (!adjacentInfo->navmesh) {
                    TESForm* form = DAT_1458cd038->GetFormByNumericID(adjacentInfo->meshID);
                    if (form)
                        adjacentMesh = dynamic_cast<NavMesh*>(form);
                }

                if (adjacentMesh.get()) {
                    adjacentMesh->SetAltered(true);
                    for (uint16_t edgeIndex = 0; edgeIndex < adjacentMesh->extraEdgeInfoCount.size; ++edgeIndex) {
                        if (static_cast<BSNavmeshExtraEdgeInfo*>(adjacentMesh->extraEdgeInfo.data)[edgeIndex].meshID ==
                            apNavmeshInfo->meshID) {
                            adjacentMesh->DeleteExtraEdgeInfo(edgeIndex);
                            --edgeIndex;
                        }
                    }
                }

                adjacentInfo->RemoveAdjacentMeshByIndex(adjacentIndex);
                adjacentMesh.Release();
            } else {
                ++adjacentIndex;
            }
        }
    }
    connectedInfosA.Destroy();
}
}   // namespace f4m_14073f110

// @f4 0x14073f390
// NavMesh::SetParentCell   navmesh.cpp:158
namespace f4m_14073f3a0 {
struct Object;

struct Member208_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x208];
	Member208_Object k208;
};

extern unsigned __int64 DAT_1458cd038;
void Pathing_GetPathingCell(unsigned __int64, unsigned __int64, void*);

void NavMesh_SetParentCell(Object* apThis, unsigned __int64 auiArg1)
{
	Pathing_GetPathingCell(DAT_1458cd038, auiArg1, &apThis->k208);
}
}   // namespace f4m_14073f3a0

// @f4 0x14073f3b0
// NavMesh::GetMatchingEdge   navmesh.cpp:2012
namespace f4m_14073f3c0 {
struct Handle_14073f3c0
{
    virtual void Release(int flags) {}
    long refCount;
};

struct RefObject_14073f3c0
{
    virtual void Release(int flags) {}
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct SourceObject_14073f3c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Handle_14073f3c0 handle;
};

bool BSNavmesh_GetMatchingEdge(Handle_14073f3c0* source, void* arg2, void* arg3, Handle_14073f3c0** out, void* arg5, void* arg6);

static inline RefObject_14073f3c0* objectFromHandle_14073f3c0(Handle_14073f3c0* handle)
{
    return reinterpret_cast<RefObject_14073f3c0*>(reinterpret_cast<char*>(handle) - 0x28);
}

bool NavMesh_GetMatchingEdge(SourceObject_14073f3c0* source, void* arg2, void* arg3, RefObject_14073f3c0** dest, void* arg5, void* arg6)
{
    Handle_14073f3c0* handle = 0;
    bool found = BSNavmesh_GetMatchingEdge(&source->handle, arg2, arg3, &handle, arg5, arg6);

    RefObject_14073f3c0* newObject = 0;
    if (handle)
        newObject = objectFromHandle_14073f3c0(handle);

    RefObject_14073f3c0* oldObject = *dest;
    if (newObject != oldObject)
    {
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);

        *dest = newObject;

        if (oldObject && _InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->Release(1);
    }

    Handle_14073f3c0* released = handle;
    if (released && _InterlockedDecrement(&released->refCount) == 0)
        released->Release(1);

    return found;
}
}   // namespace f4m_14073f3c0

// @f4 0x14073f490
// NavMesh::MakeCopy   navmesh.cpp:2041
namespace f4m_14073f4a0 {
class NavMesh;

extern bool BSTArray_CopyTo(const void* self, void* arDestArray);  // BSTArray<BSNavmeshVertex>::CopyTo
extern bool BSTArray_CopyTo_2(const void* self, void* arDestArray);  // BSTArray<BSNavmeshTriangle>::CopyTo
extern bool BSTArray_CopyTo_3(const void* self, void* arDestArray);  // BSTArray<BSNavmeshEdgeExtraInfo>::CopyTo
extern bool BSTArray_CopyTo_4(const void* self, void* arDestArray);  // BSTArray<BSNavmeshCoverEdge>::CopyTo
extern void BSTHashMapBase_CopyTo(const void* self, void* arRhs);        // BSTHashMap<uint16_t, uint16_t>::CopyTo
extern void BSNavmeshGrid_CopyTo(const void* self, void* apGrid);       // BSNavmeshGrid::CopyTo
extern bool BSTArray_CopyTo_5(const void* self, void* arDestArray);  // BSTArray<NiPointer<BSNavmeshObstacleUndoData>>::CopyTo
extern bool BSTArray_CopyTo_6(const void* self, void* arDestArray);  // BSTArray<BSNavmeshClosedDoorInfo>::CopyTo
extern bool BSTArray_CopyTo_7(const void* self, void* arDestArray);  // BSTArray<BSNavmeshWaypoint>::CopyTo
extern bool BSTArray_CopyTo_8(const void* self, void* arDestArray);  // BSTArray<BSNavmeshTriangleDoorPortal>::CopyTo
extern void BSTSetBase_CopyTo(const void* self, void* arRhs);        // BSTSet<uint32_t>::CopyTo
extern void BSTHashMapBase_CopyTo_2(const void* self, void* arRhs);        // BSTHashMap<uint32_t, uint32_t>::CopyTo
extern bool BSTArray_CopyTo_9(const void* self, void* arDestArray);  // BSTArray<BSNavmesh::DisabledLink>::CopyTo


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        T* p = rhs.pObject;
        T* old = pObject;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            pObject = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    volatile long refCount;
};

class BSNavmeshInfo : public BSIntrusiveRefCounted {};

struct BSTArrayStorage : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

struct BSTScatterTableStorage {
    uint64_t pad00;
    uint8_t pad08[0x28];
};

struct PrecutEntry {
    uint32_t key;
    void* value;  // BSTArray<uint16_t>*
    PrecutEntry* next;
};

struct PrecutIterator {
    PrecutEntry* cur;
    PrecutEntry* limit;
};

struct PrecutMap {
    __forceinline PrecutIterator Begin() const {
        PrecutIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = entries;
            bool found = false;
            while (!found && it.cur < it.limit) {
                if (it.cur->next) found = true; else ++it.cur;
            }
        }
        return it;
    }

    __forceinline PrecutIterator End() const {
        PrecutIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = it.limit;
        }
        return it;
    }

    template <class F>
    __forceinline void ForEach(F& f) const {
        int result = 1;
        PrecutIterator it = Begin();
        PrecutIterator end = End();
        while (it.cur != end.cur && result == 1) {
            result = f(it.cur->key, it.cur->value);
            do {
                ++it.cur;
            } while (it.cur < it.limit && !it.cur->next);
        }
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    void* sentinel;
    void* allocator;
    PrecutEntry* entries;
};

struct CopyPrecutsFunctor;
extern int lambda_5553ead6_op_call(const CopyPrecutsFunctor* self, uint32_t key, void* pArray);  // lambda in NavMesh::MakeCopy

struct CopyPrecutsFunctor {
    BSTSmartPointer<NavMesh>* pDest;
    int operator()(uint32_t key, void* pArray) const { return lambda_5553ead6_op_call(this, key, pArray); }
};

class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    void ClearPrecuts();

    uint64_t pad08;
    BSTArrayStorage vertices;          // 0x38
    BSTArrayStorage triangles;         // 0x50
    BSTArrayStorage edgeExtraInfo;     // 0x68
    BSTArrayStorage doorPortals;       // 0x80
    BSTArrayStorage closedDoors;       // 0x98
    BSTArrayStorage coverEdges;        // 0xb0
    uint8_t coverEdgeMap[0x30];        // 0xc8
    uint8_t navmeshGrid[0x30];         // 0xf8
    BSTArrayStorage obstacleUndoData;  // 0x128
    uint8_t pad140[0x20];
    PrecutMap precutMap;               // 0x160
    uint8_t triangleSet[0x30];         // 0x190
    uint8_t triangleMap[0x30];         // 0x1c0
    BSTArrayStorage disabledLinks;     // 0x1f0
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void MakeCopy(BSTSmartPointer<NavMesh>& spDestNavMesh) const;

    BSTSmartPointer<BSNavmeshInfo> spNavmeshInfo;  // 0x208
    uint64_t pad210;
    BSTArrayStorage waypoints;                     // 0x218
};

// src: PC_PDB_2019 0x14073f4a0
void NavMesh::MakeCopy(BSTSmartPointer<NavMesh>& spDestNavMesh) const
{
    spDestNavMesh->spNavmeshInfo = spNavmeshInfo;
    BSTArray_CopyTo(&vertices, &spDestNavMesh->vertices);
    BSTArray_CopyTo_2(&triangles, &spDestNavMesh->triangles);
    BSTArray_CopyTo_3(&edgeExtraInfo, &spDestNavMesh->edgeExtraInfo);
    BSTArray_CopyTo_4(&coverEdges, &spDestNavMesh->coverEdges);
    BSTHashMapBase_CopyTo(&coverEdgeMap, &spDestNavMesh->coverEdgeMap);
    BSNavmeshGrid_CopyTo(&navmeshGrid, &spDestNavMesh->navmeshGrid);
    BSTArray_CopyTo_5(&obstacleUndoData, &spDestNavMesh->obstacleUndoData);
    BSTArray_CopyTo_6(&closedDoors, &spDestNavMesh->closedDoors);
    BSTArray_CopyTo_7(&waypoints, &spDestNavMesh->waypoints);
    BSTArray_CopyTo_8(&doorPortals, &spDestNavMesh->doorPortals);
    BSTSetBase_CopyTo(&triangleSet, &spDestNavMesh->triangleSet);
    BSTHashMapBase_CopyTo_2(&triangleMap, &spDestNavMesh->triangleMap);
    BSTArray_CopyTo_9(&disabledLinks, &spDestNavMesh->disabledLinks);
    spDestNavMesh->ClearPrecuts();
    CopyPrecutsFunctor functor = { &spDestNavMesh };
    precutMap.ForEach(functor);
}
}   // namespace f4m_14073f4a0

// @f4 0x14073f6a0
// NavMesh::MakeCopyForObstacle   navmesh.cpp:2081
namespace f4m_14073f6b0 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    typedef V ValueType;
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140744980
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() : entry(0), last(0) {}
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }
    E& operator*() const { return *entry; }

    unsigned short GetKey() const { return entry->first; }
    typename E::ValueType& GetItem() const { return entry->second; }

    E* entry;
    E* last;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    typedef BSTScatterTableIterator<typename Kernel::Entry> iterator;

    iterator begin() const
    {
        return iterator(this->entries, this->size);
    }
    iterator end() const { return iterator(this->entries ? this->entries + this->size : 0); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableIterator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> > iterator;

    iterator begin() const { return table.begin(); }
    iterator end() const { return table.end(); }

    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshObstacleData : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& other);

    T* m_pObject;
};

class NavMesh;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Manager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

typedef BSTHashMap<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> ObstacleMap;

class BSNavmeshObstacleInfo {
public:
    ObstacleMap Map;
};

class NavMesh {
public:
    void MakeCopy(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spDestNavMesh) const;
    void MakeCopyForObstacle(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spDestNavMesh) const;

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSNavmeshObstacleInfo* pObstacles;
};

// src: PC_PDB_2019 0x14073f6b0
void NavMesh::MakeCopyForObstacle(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spDestNavMesh) const
{
    MakeCopy(spDestNavMesh);
    BSNavmeshObstacleInfo* pinfo = pObstacles;
    // Q14: the copy loop works through a local reference to the destination.
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spdest = spDestNavMesh;
    for (ObstacleMap::iterator iter = pinfo->Map.begin(), iterEnd = pinfo->Map.end(); iter != iterEnd; ++iter)
        spdest->pObstacles->Map.SetAt(iter.GetKey(), iter.GetItem());
}
}   // namespace f4m_14073f6b0

// @f4 0x14073f7f0
// NavMesh::Transform   navmesh.cpp:2029
namespace f4m_14073f800 {
struct Item;

// src: reasoned name
struct Part {
    char unknown000[1];
};

struct Object {
    char unknown000[0x28];
    Part second;
    char unknown029[0xf];
    Part first;

    void NavMesh_Transform(Item* item);
};

void BSTArray_ForEach(Part* part, Item** item);
void BSNavmesh_CreateGrid(Part* part);

// Adds the item, then updates.
void Object::NavMesh_Transform(Item* item)
{
    { Item* added = item; BSTArray_ForEach(&first, &added); } BSNavmesh_CreateGrid(&second);
}
}   // namespace f4m_14073f800

// @f4 0x1407416e0
// NavMesh::CheckNavMeshAgainstNeighbors   navmesh.cpp:2848
namespace f4m_1407416f0 {
struct CellReference {
  virtual void destroy(unsigned freeStorage);
  char formState[0x28];
  long references;
  void retain() { _InterlockedIncrement(&references); }
  void release() {
    if (!_InterlockedDecrement(&references))
      destroy(true);
  }
};
struct ReferenceLock {
  void BSReadWriteLock_LockForRead();
  void BSReadWriteLock_UnlockRead();
};
extern ReferenceLock NavMeshArray_ArrayAccessLock;
struct CellReferences {
  CellReference **data;
  unsigned capacity, allocatorState, count;
  CellReference *get(unsigned i) {
    NavMeshArray_ArrayAccessLock.BSReadWriteLock_LockForRead();
    CellReference *reference;
    if (i >= count)
      reference = 0;
    else {
      reference = data[i];
      if (reference)
        reference->retain();
    }
    NavMeshArray_ArrayAccessLock.BSReadWriteLock_UnlockRead();
    return reference;
  }
};
struct Cell;
struct WorldSpace {
  Cell *TESWorldSpace_GetCellFromKey(unsigned);
};
struct Cell {
  char form[0x40];
  unsigned char flags;
  char cellData[0x87];
  WorldSpace *world;
  void TESObjectCELL_GetDataXandY(short *, short *);
  CellReferences *TESObjectCELL_GetNavMeshArray();
};
struct CellHandle {};
struct CellStore {
  Cell *Pathing_GetCell(CellHandle *);
};
extern CellStore *DAT_1458cd038;
struct CellTask : CellReference {
  char taskData[0x208 - sizeof(CellReference)];
  CellHandle cell;
  Cell *getCell() { return DAT_1458cd038->Pathing_GetCell(&cell); }
  WorldSpace *getWorld() {
    Cell *current = getCell();
    return current->flags & 1 ? 0 : current->world;
  }
};
bool NavMesh_CheckNavMeshAgainstNeighbors(CellTask *task) {
  if (!task->getCell() || (task->getCell()->flags & 1))
    return true;
  {
    if (task)
      task->retain();
    short x, y;
    task->getCell()->TESObjectCELL_GetDataXandY(&x, &y);
    {
      WorldSpace *world = task->getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x - 1)) << 16) |
                     static_cast<unsigned short>(y);
      Cell *neighbor = world->TESWorldSpace_GetCellFromKey(key);
      if (neighbor && neighbor->TESObjectCELL_GetNavMeshArray()) {
        for (unsigned i = 0; i < neighbor->TESObjectCELL_GetNavMeshArray()->count; ++i)
          neighbor->TESObjectCELL_GetNavMeshArray()->get(i)->release();
      }
    }
    {
      WorldSpace *world = task->getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x + 1)) << 16) |
                     static_cast<unsigned short>(y);
      Cell *neighbor = world->TESWorldSpace_GetCellFromKey(key);
      if (neighbor && neighbor->TESObjectCELL_GetNavMeshArray()) {
        for (unsigned i = 0; i < neighbor->TESObjectCELL_GetNavMeshArray()->count; ++i)
          neighbor->TESObjectCELL_GetNavMeshArray()->get(i)->release();
      }
    }
    {
      WorldSpace *world = task->getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x)) << 16) |
                     static_cast<unsigned short>(y - 1);
      Cell *neighbor = world->TESWorldSpace_GetCellFromKey(key);
      if (neighbor && neighbor->TESObjectCELL_GetNavMeshArray()) {
        for (unsigned i = 0; i < neighbor->TESObjectCELL_GetNavMeshArray()->count; ++i)
          neighbor->TESObjectCELL_GetNavMeshArray()->get(i)->release();
      }
    }
    {
      WorldSpace *world = task->getWorld();
      unsigned key = (static_cast<unsigned>(static_cast<short>(x)) << 16) |
                     static_cast<unsigned short>(y + 1);
      Cell *neighbor = world->TESWorldSpace_GetCellFromKey(key);
      if (neighbor && neighbor->TESObjectCELL_GetNavMeshArray()) {
        for (unsigned i = 0; i < neighbor->TESObjectCELL_GetNavMeshArray()->count; ++i)
          neighbor->TESObjectCELL_GetNavMeshArray()->get(i)->release();
      }
    }
    if (task)
      task->release();
  }
  return true;
}
}   // namespace f4m_1407416f0

// @f4 0x140741bf0
// NavMesh::CheckCollinear   navmesh.cpp:2970
namespace f4m_140741c00 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
  NiPoint3 operator-(const NiPoint3 &pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 Cross(const NiPoint3 &pt) const {
    return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
  }
};

template <class T> inline T NiMax(T a, T b) { return a > b ? a : b; }
extern const float DAT_142c8951c;
class NavMesh {
public:
  char pad00[0x38];
  NiPoint3 *pVertices;
  bool CheckCollinear(unsigned short ausVertex1, unsigned short ausVertex2, unsigned short ausVertex3);
};

// src: PC_PDB_2019 0x140741c00
bool NavMesh::CheckCollinear(unsigned short ausVertex1, unsigned short ausVertex2, unsigned short ausVertex3) {
  NiPoint3 edge1 = pVertices[ausVertex2] - pVertices[ausVertex1];
  NiPoint3 edge2 = pVertices[ausVertex3] - pVertices[ausVertex1];
  NiPoint3 edge3 = pVertices[ausVertex3] - pVertices[ausVertex2];
  float fMaxLength = NiMax(NiMax(edge1.SqrLength(), edge2.SqrLength()), edge3.SqrLength());
  return !(edge1.Cross(edge2).SqrLength() / fMaxLength >= DAT_142c8951c);
}
}   // namespace f4m_140741c00

// @f4 0x140741db0
// NavMesh::ClearCoverData   navmesh.cpp:2985
namespace f4m_140741dc0 {
void BSTArrayHeapAllocator_Deallocate(void* allocator);   // frees an array's heap buffer

// An entry of the flagged list (24 bytes): flags at +0x10.
struct E1DC0Entry {
    char unk00[0x10];   // 00
    uint32_t flags;     // 10
    char unk14[0x04];   // 14
};

// A slot of the slot table (16 bytes): something held at +0x08.
struct E1DC0Slot {
    char unk00[0x08];   // 00
    void* held;         // 08
};

void BSTScatterTableKernel_NoOpFunctor(E1DC0Slot* slot, void* unk);   // releases what a slot holds
void BSNavmesh_DeleteOrphanVertices(void* part);                   // resets the part at +0x28

// The pending work: an array's data and size.
struct E1DC0Pending {
    void* data;          // 00
    char unk08[0x08];    // 08
    uint32_t size;       // 10
    char unk14[0x04];    // 14

    __forceinline void Clear()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
    }
};

// The owner of the lists.
class E1DC0Owner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Refresh(bool unk);  // 41

    char unk08[0x20];          // 08
    char part[0x28];           // 28
    E1DC0Entry* entries;       // 50
    char unk58[0x08];          // 58
    uint32_t entryCount;       // 60
    char unk64[0x4C];          // 64
    E1DC0Pending pending;      // B0
    char unkC8[0x0C];          // C8
    uint32_t slotCount;        // D4
    uint32_t unkD8;            // D8
    uint32_t unkDC;            // DC
    char unkE0[0x10];          // E0
    E1DC0Slot* slots;          // F0
};

extern uint32_t NAVMESH_COVER_HAS_COVER_MASK;  // the flag bits to clear

// src: reasoned name (clears flags and pending work; the real name is not known yet).
// Clears the flag bits from every entry; when work is pending, frees it, empties the slots and resets the part.
// Refreshes the owner when anything changed or was pending.
void NavMesh_ClearCoverData(E1DC0Owner* owner)
{
    bool changed = false;
    uint16_t i = 0;
    if (i < owner->entryCount) {
        const uint32_t mask = NAVMESH_COVER_HAS_COVER_MASK;
        do {
            E1DC0Entry* entry = &owner->entries[i];
            const uint32_t flags = entry->flags;
            if ((mask & flags) > 0) {
                changed = true;
                entry->flags = ~mask & flags;
            }
            ++i;
        } while (i < owner->entryCount);
    }
    if (owner->pending.size) {
        owner->pending.Clear();
        E1DC0Slot* slot = owner->slots;
        if (slot) {
            uint32_t remaining = owner->slotCount;
            while (remaining) {
                --remaining;
                if (slot->held) {
                    BSTScatterTableKernel_NoOpFunctor(slot, reinterpret_cast<char*>(slot) + 2);
                    slot->held = NULL;
                }
                ++slot;
            }
        } else {
            owner->slotCount = 0;
        }
        owner->unkD8 = owner->slotCount;
        owner->unkDC = owner->slotCount;
        BSNavmesh_DeleteOrphanVertices(owner->part);
    } else if (!changed) {
        return;
    }
    owner->Refresh(true);
}
}   // namespace f4m_140741dc0

// @f4 0x140741f80
// <lambda_fcdff03beeecc409e190a04855c90702>::operator()   navmesh.cpp:377
namespace f4m_140741f90 {
// addr: 0x140741f90
// src: PC_PDB_2019 0x140741f90
// src: reasoned from the shipped code

struct TriArray_140741f90 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct LambdaClosure_140741f90
{
    unsigned __int16* aiTri;
    unsigned int* itriSize;
};

// <lambda_fcdff03beeecc409e190a04855c90702>::operator()
uint32_t lambda_fcdff03b_op_call(LambdaClosure_140741f90* closure, unsigned int /* __formal */, TriArray_140741f90* apTrisA)
{
    if (apTrisA) {
        const unsigned __int16& tri = *closure->aiTri;
        uint32_t index = 0xFFFFFFFF;
        for (int i = 0; (uint32_t)i < apTrisA->size && index == 0xFFFFFFFF; ++i) {
            if (((unsigned __int16*)apTrisA->data)[i] == tri) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            uint32_t count = 1;
            uint32_t tail = apTrisA->size - index - 1;
            if (tail < count) {
                count = tail;
            }
            apTrisA->MoveItems(apTrisA->data, index, apTrisA->size - count, count, sizeof(unsigned __int16));
            --apTrisA->size;
        }

        const unsigned int& triSize = *closure->itriSize;
        uint32_t size2 = apTrisA->size;
        uint32_t replaceIndex = 0xFFFFFFFF;
        for (int i = 0; (uint32_t)i < size2 && replaceIndex == 0xFFFFFFFF; ++i) {
            if (((unsigned __int16*)apTrisA->data)[i] == triSize) {
                replaceIndex = i;
            }
        }
        if (replaceIndex != 0xFFFFFFFF) {
            ((unsigned __int16*)apTrisA->data)[replaceIndex] = *closure->aiTri;
        }
    }
    return 1;
}
}   // namespace f4m_140741f90

// @f4 0x140742090
// <lambda_280e6e1211cbebd7bb7587ef7f119b3d>::operator()   navmesh.cpp:1529
namespace f4m_1407420a0 {
// <lambda_280e6e1211cbebd7bb7587ef7f119b3d>::operator() (NavMesh.cpp)
// src: PC_PDB_2019 0x1407420a0
struct ExtraEdgeInfo_1407420a0
{
    unsigned int uiPad;      // +0x00
    unsigned int uiPortalID; // +0x04
    unsigned short usTri;    // +0x08
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetID_1407420a0() const; // slot 1
    void DeleteExtraEdgeInfo(unsigned short ausIndex);
    char pad08[0x30];
    unsigned int uiTriangleCount;                  // +0x38
    char pad3c[0x04];
    ExtraEdgeInfo_1407420a0* pExtraEdgeInfo;       // +0x40
    char pad48[0x08];
    unsigned int uiExtraEdgeInfoCount;             // +0x50
};

struct NavMeshForm_1407420a0
{
    char pad00[0x28];
    BSNavmesh kNavmesh; // +0x28
};

struct SmartPtr_1407420a0 { NavMeshForm_1407420a0* pObj; NavMeshForm_1407420a0* operator->() const { return pObj; } };

struct Lambda_1407420a0
{
    bool lambda_280e6e12_op_call(const SmartPtr_1407420a0& arspNavmeshToFix, const SmartPtr_1407420a0& arspNavmeshTrianglesWereDeletedFrom, unsigned short aTriIndex) const;
};

bool Lambda_1407420a0::lambda_280e6e12_op_call(const SmartPtr_1407420a0& arspNavmeshToFix, const SmartPtr_1407420a0& arspNavmeshTrianglesWereDeletedFrom, unsigned short aTriIndex) const
{
    bool bChanged = false;
    for (unsigned short i = 0; i < arspNavmeshToFix->kNavmesh.uiExtraEdgeInfoCount; ++i)
    {
        ExtraEdgeInfo_1407420a0* pInfo = &arspNavmeshToFix->kNavmesh.pExtraEdgeInfo[i];
        if (pInfo->uiPortalID == arspNavmeshTrianglesWereDeletedFrom->kNavmesh.GetID_1407420a0())
        {
            if (pInfo->usTri != 0xffff)
            {
                if (aTriIndex == pInfo->usTri)
                {
                    arspNavmeshToFix->kNavmesh.DeleteExtraEdgeInfo(i);
                    --i;
                    bChanged = true;
                }
                else if (pInfo->usTri >= arspNavmeshTrianglesWereDeletedFrom->kNavmesh.uiTriangleCount)
                {
                    pInfo->usTri = aTriIndex;
                    bChanged = true;
                }
            }
        }
    }
    return bChanged;
}
}   // namespace f4m_1407420a0

// @f4 0x1407421a0
// <lambda_5553ead6de27641be22be6eb19cbf32f>::operator()   navmesh.cpp:2063
namespace f4m_1407421b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct IndexArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies the source array into the target array.
void BSTArray_CopyTo_10(IndexArray* source, IndexArray* target);

struct IndexMapInsertHint {
};

struct IndexMapEntry {
    uint32_t key;
    IndexArray* value;
    IndexMapEntry* next;
};

struct IndexMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    IndexMapEntry* sentinel;
    void* unk18;
    IndexMapEntry* entries;

    bool BSTScatterTableKernel_SetAt(IndexMapEntry* table, uint32_t hash, const uint32_t& key, IndexArray* const& value, IndexMapInsertHint& hint);
    void BSTScatterTableBase_Rehash();
};

class IndexMapOwner;

struct IndexMapOwnerRef {
    IndexMapOwner* owner;
};

struct IndexMapUpdater {
    IndexMapOwnerRef* target;

    int lambda_5553ead6_op_call(uint32_t key, IndexArray* source);
};

// Stores a heap copy of the source array in the owner's map under the key.
int IndexMapUpdater::lambda_5553ead6_op_call(uint32_t key, IndexArray* source)
{
    if (source && source->base.size > 0) {
        uint32_t id = key;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        IndexArray* copy = static_cast<IndexArray*>(DAT_1438cc980.Allocate(sizeof(IndexArray), 0, false));
        if (copy) {
            BSTArrayHeapAllocator_ctor(&copy->allocator);
            BSTArrayBase_ctor(&copy->base);
        } else {
            copy = 0;
        }
        IndexArray* value = copy;
        BSTArray_CopyTo_10(source, copy);
        IndexMap& map = *reinterpret_cast<IndexMap*>(reinterpret_cast<uint8_t*>(target->owner) + 0x168);
        uint32_t crc;
        BSCRC32_GenerateCRC(crc, id, 0);
        uint32_t hash = crc;
        IndexMapInsertHint hint;
        while (!map.BSTScatterTableKernel_SetAt(map.entries, hash, key, value, hint))
            map.BSTScatterTableBase_Rehash();
    }
    return 1;
}
}   // namespace f4m_1407421b0

// @f4 0x1407422f0
// <lambda_8ece5a94ffba404883d45baae40bed56>::operator()   navmesh.cpp:2085
namespace f4m_140742300 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x140];
    Object4* m140; // +0x140
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char BSTScatterTableKernel_SetAt_2(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_2(void*);
void BSCRC32_GenerateCRC(void*, int, int);

int lambda_8ece5a94_op_call(Object* apArg1, unsigned short apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    Object5* value = (Object5*)&apArg1->m0->m0->m140->m8;
    BSCRC32_GenerateCRC(&tmp, apArg2, 0);
    int value2 = tmp;
    if ((BSTScatterTableKernel_SetAt_2(value, value->m20, tmp, &apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_2(value);
        } while ((BSTScatterTableKernel_SetAt_2(value, value->m20, value2, &apArg2, apArg3, &tmp2)) == 0);
    }
    return 1;
}
}   // namespace f4m_140742300

// @f4 0x1407423b0
// <lambda_3236ddfd182cd3bb97075c0ff121e367>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407423c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3236ddfd_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407423c0

// @f4 0x140742430
// <lambda_aa029c54ec4efcdc22216da2285b32eb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140742440 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_aa029c54_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140742440

// @f4 0x140742500
// <lambda_92b51da409fa52583ea579523a14b364>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140742510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_92b51da4_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140742510

// @f4 0x140742550
// <lambda_92b51da409fa52583ea579523a14b364>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140742560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_92b51da4(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140742560

// @f4 0x1407425d0
// <lambda_c8bfad9ace32752cf54f5df810ee6911>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407425e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c8bfad9a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407425e0

// @f4 0x1407425f0
// <lambda_c8bfad9ace32752cf54f5df810ee6911>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140742600 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_c8bfad9a(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140742600

// @f4 0x140742650
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:606
namespace f4m_140742660 {
struct ScatterEntry_140742660 {
    uint16_t key;
    uint16_t val;
    uint8_t padVal[4];
    ScatterEntry_140742660* next;
};

struct OutFunctor_140742660 {
    uint16_t* outVal;
};

struct ScatterTable_140742660 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry_140742660* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140742660* entries, uint32_t hash, const uint16_t& key, OutFunctor_140742660& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140742660
bool ScatterTable_140742660::ConditionalRemoveAt(ScatterEntry_140742660* entries, uint32_t hash, const uint16_t& key, OutFunctor_140742660& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140742660* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint16_t k = key;
            ScatterEntry_140742660* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    *out.outVal = cur->val;
                    ScatterEntry_140742660* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry_140742660), next, sizeof(ScatterEntry_140742660));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140742660

// @f4 0x1407428c0
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::ConstructItems<BSNavmeshVertex const &>   bstarray.inl:1352
namespace f4m_1407428d0 {
// A point in 3D space: three floats, copied member by member (members and the copy
// constructor inferred).
class NiPoint3 {
public:
	NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}

	float x;
	float y;
	float z;
};

// One navmesh vertex: its location, 12 bytes.  src: PC_PDB_2019 0x1407428d0
struct BSNavmeshVertex {
	NiPoint3 Location;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1407428d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0);
};

// Copy-constructs aiCount elements from aP0, starting at aiStartIndex.
// src: PC_PDB_2019 0x1407428d0
template <class T, class Allocator>
template <class P0>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0);
	}
}

template void BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::
	ConstructItems<const BSNavmeshVertex&>(uint32_t, uint32_t, const BSNavmeshVertex&);
}   // namespace f4m_1407428d0

// @f4 0x1407429b0
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::ConstructItems<BSNavmeshWaypoint const &>   bstarray.inl:1352
namespace f4m_1407429c0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

struct BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned flags;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1407429c0
void BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::ConstructItems<const BSNavmeshWaypoint&>(
    unsigned aiStartIndex, unsigned aiCount, const BSNavmeshWaypoint& aP0)
{
    BSNavmeshWaypoint* next = static_cast<BSNavmeshWaypoint*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSNavmeshWaypoint(aP0);
}
}   // namespace f4m_1407429c0

// @f4 0x140742be0
// BSTArray<unsigned short,BSTArrayHeapAllocator>::CopyTo<unsigned short,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140742bf0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140742bf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140742bf0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown140742bf0Iterator {
public:
    explicit Unknown140742bf0Iterator(uint16_t* item) : item(item) {}
    uint16_t& operator*() const { return *item; }
    Unknown140742bf0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140742bf0Iterator& other) const { return item != other.item; }

    uint16_t* item;
};

class Unknown140742bf0Array;

bool BSTArray_SetSize(Unknown140742bf0Array* array, uint32_t size);

// A BSTArray of 16-bit values on the heap allocator.  src: PC_PDB_2019 0x140742bf0
class Unknown140742bf0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140742bf0Iterator begin()
    {
        uint16_t* first = nullptr;
        if (size) {
            first = static_cast<uint16_t*>(data);
        }
        return Unknown140742bf0Iterator(first);
    }
    Unknown140742bf0Iterator end()
    {
        uint16_t* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<uint16_t*>(data) + size;
        }
        return Unknown140742bf0Iterator(last);
    }

    uint16_t& operator[](uint32_t index) { return static_cast<uint16_t*>(data)[index]; }

    // Copies every value of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_10(Unknown140742bf0Array& arDestArray);
};

// src: PC_PDB_2019 0x140742bf0
bool Unknown140742bf0Array::BSTArray_CopyTo_10(Unknown140742bf0Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown140742bf0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(uint16_t))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown140742bf0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(uint16_t));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) uint16_t(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140742bf0

// @f4 0x140742d70
// BSTHashMapBase<BSTHashMapTraits<unsigned short,unsigned short,BSTDefaultScatterTable<unsigned short,unsigned short> > >::CopyTo<BSTHashMapTraits<unsigned short,unsigned short,BSTDefaultScatterTable<un   bsthashmap.inl:35
namespace f4m_140742d80 {
struct Entry_140742d80
{
    uint16_t key;           // 0x00
    uint16_t value;         // 0x02
    uint32_t pad04;
    void* next;             // 0x08
};

struct HashMap_140742d80;

struct CopyKV_140742d80
{
    HashMap_140742d80* dst;
};

struct HashMap_140742d80
{
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;                  // 0x0c
    uint32_t freeList;                  // 0x10
    uint32_t freeCount;                 // 0x14
    uint64_t pad18;
    uint64_t pad20;
    Entry_140742d80* entries;           // 0x28

    void CopyTo(HashMap_140742d80& arRhs) const;
};

void BSTScatterTableBase_ForEachImpl(const void* table, const CopyKV_140742d80* fn);
void BSTScatterTableKernel_NoOpFunctor(const uint16_t& key, const uint16_t& value);

// src: PC_PDB_2019 0x140742d80
void HashMap_140742d80::CopyTo(HashMap_140742d80& arRhs) const
{
    if (this == &arRhs)
        return;
    if (arRhs.entries)
    {
        uint32_t n = arRhs.capacity;
        if (n)
        {
            Entry_140742d80* e = arRhs.entries;
            while (n--)
            {
                if (e->next)
                {
                    BSTScatterTableKernel_NoOpFunctor(e->key, e->value);
                    e->next = 0;
                }
                ++e;
            }
        }
    }
    else
    {
        arRhs.capacity = 0;
    }
    arRhs.freeList = arRhs.capacity;
    arRhs.freeCount = arRhs.capacity;
    CopyKV_140742d80 fn = { &arRhs };
    BSTScatterTableBase_ForEachImpl((const char*)this + 8, &fn);
}
}   // namespace f4m_140742d80

// @f4 0x140742e10
// BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTDefaultScatterTable<unsigned int,unsigned int> > >::CopyTo<BSTHashMapTraits<unsigned int,unsigned int,BSTDefaultScatterTable<unsigned int,u   bsthashmap.inl:35
namespace f4m_140742e20 {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void BSTScatterTableKernel_NoOpFunctor_2(void* object, void* field);
extern void BSTScatterTableBase_ForEachImpl_2(Inner* inner, Container** source);

void BSTHashMapBase_CopyTo_2(Container* self, Container* source)
{
    if (self == source)
        return;

    Entry* entry = source->inner.data;
    if (entry != 0) {
        uint32_t count = source->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        source->inner.count = 0;
    }

    uint32_t count = source->inner.count;
    source->inner.count10 = count;
    source->inner.count14 = count;
    Container* temp = source;
    BSTScatterTableBase_ForEachImpl_2(&self->inner, &temp);
}
}   // namespace f4m_140742e20

// @f4 0x140742eb0
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::CopyTo<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >   bstset.h:107
namespace f4m_140742ec0 {
// 0x140742ec0: releases an array of small entries on "other" and then hands the
// repacked holder to a helper that works on the block at holder + 8.

struct Entry {
    void* first;
    void* second;
};

struct Holder {
    uint8_t pad00[0x08];
    uint32_t field08;
    uint32_t count;
    uint32_t field10;
    uint32_t field14;
    uint8_t pad18[0x10];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(void* left, void* right);
void BSTScatterTableBase_ForEachImpl_3(void* target, void* context);

void BSTSetBase_CopyTo(Holder* holder, Holder* other)
{
    if (holder == other)
        return;

    Entry* entry = other->entries;
    if (entry != 0) {
        uint32_t remaining = other->count;
        while (remaining != 0) {
            --remaining;
            if (entry->second != 0) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, entry);
                entry->second = 0;
            }
            ++entry;
        }
    } else {
        other->count = 0;
    }

    uint32_t total = other->count;
    other->field10 = total;
    other->field14 = total;

    Holder* source = other;
    Holder** slot = &source;
    BSTScatterTableBase_ForEachImpl_3(&holder->field08, &slot);
}
}   // namespace f4m_140742ec0

// @f4 0x140742f50
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::CopyTo<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140742f60 {
class NavmeshDoorRef
{
public:
    virtual ~NavmeshDoorRef();

    uint32_t uiRefCount;
};

struct NavmeshDoorRefPtr
{
    NavmeshDoorRefPtr& operator=(const NavmeshDoorRefPtr& arOther)
    {
        NavmeshDoorRef* pNew = arOther.pObject;
        NavmeshDoorRef* pOld = pObject;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            pObject = pNew;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    NavmeshDoorRef* pObject;
};

struct BSNavmeshClosedDoorInfo
{
    NavmeshDoorRefPtr spDoor;
    uint16_t usTriangle;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140742f60
template <>
template <>
bool BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::CopyTo<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>(BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshClosedDoorInfo)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140742f60

// @f4 0x1407430f0
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::CopyTo<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140743100 {
struct BSNavmeshEdgePortal
{
    BSNavmeshEdgePortal& operator=(const BSNavmeshEdgePortal& arOther)
    {
        uiOtherMeshID = arOther.uiOtherMeshID;
        usTriangle = arOther.usTriangle;
        ucEdgeIndex = arOther.ucEdgeIndex;
        return *this;
    }

    uint32_t uiOtherMeshID;
    uint16_t usTriangle;
    uint8_t ucEdgeIndex;
};

struct BSNavmeshEdgeExtraInfo
{
    uint32_t eType;
    BSNavmeshEdgePortal kPortal;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140743100
template <>
template <>
bool BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::CopyTo<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>(BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshEdgeExtraInfo)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140743100

// @f4 0x140743270
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::CopyTo<BSNavmeshTriangle,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140743280 {
struct BSNavmeshTriangle
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140743280
template <>
template <>
bool BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::CopyTo<BSNavmeshTriangle, BSTArrayHeapAllocator>(BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshTriangle)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140743280

// @f4 0x1407433f0
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::CopyTo<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140743400 {
class NavmeshPortalDoorRef
{
public:
    virtual ~NavmeshPortalDoorRef();

    uint32_t uiRefCount;
};

struct NavmeshPortalDoorRefPtr
{
    NavmeshPortalDoorRefPtr& operator=(const NavmeshPortalDoorRefPtr& arOther)
    {
        NavmeshPortalDoorRef* pNew = arOther.pObject;
        NavmeshPortalDoorRef* pOld = pObject;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            pObject = pNew;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    NavmeshPortalDoorRef* pObject;
};

struct BSNavmeshTriangleDoorPortal
{
    NavmeshPortalDoorRefPtr spDoor;
    uint16_t usTriangle;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140743400
template <>
template <>
bool BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::CopyTo<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>(BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshTriangleDoorPortal)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140743400

// @f4 0x140743590
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::CopyTo<BSNavmeshVertex,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1407435a0 {
struct BSNavmeshVertex
{
    NiPoint3 location;
};



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1407435a0
template <>
template <>
bool BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::CopyTo<BSNavmeshVertex, BSTArrayHeapAllocator>(BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            { BSNavmeshVertex& rDest = arDestArray[uiIndex++]; rDest.location.x = rItem.location.x; rDest.location.y = rItem.location.y; rDest.location.z = rItem.location.z; }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshVertex)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    { BSNavmeshVertex& rDest = arDestArray[uiIndex++]; rDest.location.x = rItem.location.x; rDest.location.y = rItem.location.y; rDest.location.z = rItem.location.z; }
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1407435a0

// @f4 0x1407436f0
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::CopyTo<BSNavmeshWaypoint,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140743700 {
struct BSNavmeshWaypoint
{
    BSNavmeshWaypoint& operator=(const BSNavmeshWaypoint& arOther)
    {
        fX = arOther.fX;
        fY = arOther.fY;
        fZ = arOther.fZ;
        usTriangle = arOther.usTriangle;
        uiFlags = arOther.uiFlags;
        return *this;
    }

    float fX;
    float fY;
    float fZ;
    uint16_t usTriangle;
    uint32_t uiFlags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140743700
template <>
template <>
bool BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::CopyTo<BSNavmeshWaypoint, BSTArrayHeapAllocator>(BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmeshWaypoint)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140743700

// @f4 0x140743890
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::CopyTo<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1407438a0 {
class BSNavmesh {
public:
    struct DisabledLink
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1407438a0
template <>
template <>
bool BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::CopyTo<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>(BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSNavmesh::DisabledLink)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1407438a0

// @f4 0x1407439f0
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::CopyTo<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140743a00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140743a00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140743a00Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class Unknown140743a00Object {
public:
    virtual ~Unknown140743a00Object();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

// Holds a reference to an Unknown140743a00Object.
class Unknown140743a00Ptr {
public:
    Unknown140743a00Ptr(const Unknown140743a00Ptr& other) : object(other.object)
    {
        Unknown140743a00Object* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }
    Unknown140743a00Ptr& operator=(const Unknown140743a00Ptr& other)
    {
        Unknown140743a00Object* old = object;
        Unknown140743a00Object* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRef();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    Unknown140743a00Object* object;
};

// A position in the array.
class Unknown140743a00Iterator {
public:
    explicit Unknown140743a00Iterator(Unknown140743a00Ptr* item) : item(item) {}
    Unknown140743a00Ptr& operator*() const { return *item; }
    Unknown140743a00Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140743a00Iterator& other) const { return item != other.item; }

    Unknown140743a00Ptr* item;
};

class Unknown140743a00Array;

void BSTArray_SetSize_2(Unknown140743a00Array* array, uint32_t size);

// A BSTArray of references on the heap allocator.
class Unknown140743a00Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140743a00Iterator begin()
    {
        Unknown140743a00Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140743a00Ptr*>(data);
        }
        return Unknown140743a00Iterator(first);
    }
    Unknown140743a00Iterator end()
    {
        Unknown140743a00Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140743a00Ptr*>(data) + size;
        }
        return Unknown140743a00Iterator(last);
    }

    Unknown140743a00Ptr& operator[](uint32_t index) { return static_cast<Unknown140743a00Ptr*>(data)[index]; }

    void Add(const Unknown140743a00Ptr& item)
    {
        Unknown140743a00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140743a00Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140743a00Ptr*>(data) + index) Unknown140743a00Ptr(item);
        }
    }

    // Copies every reference of this array into other; false when other cannot grow.
    bool BSTArray_CopyTo_5(Unknown140743a00Array& other);
};

bool Unknown140743a00Array::BSTArray_CopyTo_5(Unknown140743a00Array& other)
{
    if (other.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++] = item;
        }
        BSTArray_SetSize_2(&other, size);
        return true;
    } else {
        if (other.capacity < size) {
            Unknown140743a00Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &other;
            if (!BSTArrayBase_SetAllocSize(&other, functor, other.capacity, size, sizeof(Unknown140743a00Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                other[index++] = item;
            } else {
                Unknown140743a00Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &other;
                uint32_t added = other.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), other.capacity, sizeof(Unknown140743a00Ptr));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown140743a00Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140743a00

// @f4 0x140743bd0
// BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>::CopyTo<BSNavmeshCoverEdge,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140743be0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140743be0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140743be0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140743be0Iterator {
public:
    explicit Unknown140743be0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140743be0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140743be0Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140743be0Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140743be0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140743be0Item* T;

    Unknown140743be0Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140743be0Iterator<const T>(first);
    }
    Unknown140743be0Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140743be0Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140743be0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140743be0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_SetSize_3(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_4(const Unknown140743be0Array* source, Unknown140743be0Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_SetSize_3(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140743be0

// @f4 0x140743d60
// Find<unsigned short,ArrayEqualFunctor<unsigned short,unsigned short>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_140743d70 {
struct ShortIndexArray
{
    uint16_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t Find_f(const uint16_t& value, uint32_t first) const;
};

uint32_t ShortIndexArray::Find_f(const uint16_t& value, uint32_t first) const
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = first; index < count && found == uint32_t(-1); ++index)
    {
        if (entries[index] == value)
            found = index;
    }
    return found;
}
}   // namespace f4m_140743d70

// @f4 0x140743db0
// Find<unsigned short,ArrayEqualFunctor<unsigned short,unsigned int>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_140743dc0 {
struct SearchKey
{
    uint32_t value;
};

struct SearchObject
{
    uint16_t* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_2(SearchObject* object, SearchKey* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    uint64_t index = startIndex;
    while (startIndex < count)
    {
        if (result != -1)
            break;
        if (object->entries[index] == target->value)
            result = startIndex;
        ++startIndex;
        ++index;
    }
    return result;
}
}   // namespace f4m_140743dc0

// @f4 0x140743e00
// Find<unsigned short,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:220
namespace f4m_140743e10 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt0Stride2(const BSTArrayHeapAllocator* entries, const uint16_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140743e10

// @f4 0x140743e50
// Find<unsigned short,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:220
namespace f4m_140743e60 {
struct UInt16Array_140743e60
{
    uint16_t* data;     
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;      
};

uint32_t Find_3(const UInt16Array_140743e60* array, const uint32_t* value)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < array->size && found == UINT32_MAX; ++index)
    {
        if (array->data[index] == *value)
            found = index;
    }
    return found;
}
}   // namespace f4m_140743e60

// @f4 0x140743ea0
// NavMesh::FloodFillTrianglesRecursive_Priv<BSScrapArrayAllocator>   navmesh.cpp:1469
namespace f4m_140743eb0 {
// src: PC_PDB_2019 0x140743eb0
class BSScrapArrayAllocator
{
public:
    void* pAllocator;     // +0x00
    void* data;           // +0x08
    uint32_t capacity;    // +0x10
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        unsigned int uiIndex = BSTArrayBase::AddUninitialized(kAllocator, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pSlot = (T*)this->data + uiIndex;
            if (pSlot)
                new (pSlot) T(arItem);
        }
        return uiIndex;
    }
};

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];   // +0x00
    unsigned short Triangles[3];  // +0x06
    char pad0c[4];
    unsigned int uiFlags;         // +0x10
    char pad14[4];
    bool IsFound() const { return (uiFlags >> 11) & 1; }
    void SetFound() { uiFlags |= 0x800; }
};

class NavMesh
{
public:
    template <class A> void FloodFillTrianglesRecursive_Priv(unsigned short ausStartTriangle, BSTArray<unsigned short, A>* apTriangles);
    char pad00[0x50];
    BSNavmeshTriangle* pTriangles;    // +0x50
    char pad58[8];
    unsigned int uiTriangleCount;     // +0x60
};

template <class A> void NavMesh::FloodFillTrianglesRecursive_Priv(unsigned short ausStartTriangle, BSTArray<unsigned short, A>* apTriangles)
{
    if (ausStartTriangle > uiTriangleCount)
        return;
    if (pTriangles[ausStartTriangle].IsFound())
        return;
    if (apTriangles)
        apTriangles->Add(ausStartTriangle);
    pTriangles[ausStartTriangle].SetFound();
    for (int i = 0; i < 3; ++i)
    {
        unsigned short usNeighbor = pTriangles[ausStartTriangle].Triangles[i];
        if (usNeighbor != 0xFFFF && !(pTriangles[ausStartTriangle].uiFlags & (1 << i)))
            FloodFillTrianglesRecursive_Priv(usNeighbor, apTriangles);
    }
}

template void NavMesh::FloodFillTrianglesRecursive_Priv<BSScrapArrayAllocator>(unsigned short, BSTArray<unsigned short, BSScrapArrayAllocator>*);
}   // namespace f4m_140743eb0

// @f4 0x140743fc0
// NavMesh::FloodFillTrianglesRecursive_Priv<BSTArrayHeapAllocator>   navmesh.cpp:1469
namespace f4m_140743fd0 {
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Appends one element and returns its index.  src: PC_PDB_2019 (member name)
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
        return index;
    }
};

// One triangle of a navmesh.  src: reasoned name
struct NavMeshTriangle {
    uint16_t vertices[3];   // src: reasoned name
    uint16_t neighbors[3];  // src: reasoned name (0xFFFF when the edge has no triangle)
    uint32_t unk0C;
    uint32_t flags;         // src: reasoned name (bits 0-2: edge leads to another navmesh; bit 11: visited)
    uint32_t unk14;
};

// src: PC_PDB_2019 (class name)
class NavMesh {
private:
    template <class Allocator>
    void FloodFillTrianglesRecursive_Priv(uint16_t triangle, BSTArray<uint16_t, Allocator>* visited);

public:

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BSTArray<NavMeshTriangle, BSTArrayHeapAllocator> triangles;  // src: reasoned name
};

// Marks a triangle and every triangle reachable from it through inner edges as visited, collecting their indices.
// src: PC_PDB_2019 0x140743fd0
template <>
void NavMesh::FloodFillTrianglesRecursive_Priv<BSTArrayHeapAllocator>(uint16_t triangle, BSTArray<uint16_t, BSTArrayHeapAllocator>* visited)
{
    if (triangle > triangles.size) {
        return;
    }
    bool alreadyVisited = (static_cast<NavMeshTriangle*>(triangles.data)[triangle].flags >> 11) & 1;
    if (alreadyVisited) {
        return;
    }
    if (visited) {
        visited->Add(triangle);
    }
    NavMeshTriangle* triangleData = static_cast<NavMeshTriangle*>(triangles.data);
    triangleData[triangle].flags |= 0x800;
    for (uint32_t edge = 0; edge < 3; ++edge) {
        uint16_t neighbor = static_cast<NavMeshTriangle*>(triangles.data)[triangle].neighbors[edge];
        if (neighbor != 0xFFFF && !(static_cast<NavMeshTriangle*>(triangles.data)[triangle].flags & (1 << edge))) {
            FloodFillTrianglesRecursive_Priv(neighbor, visited);
        }
    }
}
}   // namespace f4m_140743fd0

// @f4 0x1407440f0
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeap   bstset.h:102
namespace f4m_140744100 {
void BSTScatterTableBase_ForEachImpl_3(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_3((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140744100

// @f4 0x1407441f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1505
namespace f4m_140744200 {
extern "C" {
    void BSCRC32_GenerateCRC(void* outHash, uint16_t key, int seed);
    bool BSTScatterTableKernel_SetAt_3(void* tbl, void* entries, uint32_t hash, const uint16_t* keyPtr, const void* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_3(void* tbl);
}

struct Val_140744200 {
    uint8_t data[6];
};

struct Entry_140744200 {
    uint16_t key;
    Val_140744200 val;
    Entry_140744200* next;
};

struct Table_140744200 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_140744200* entries;

    void InsertOrGrow(const uint16_t& k, const Val_140744200& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_3(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_3(this);
            } while (!BSTScatterTableKernel_SetAt_3(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_140744200 {
    uint64_t pad0;
    Table_140744200 tbl;
};

struct DstWrap_140744200 {
    Outer_140744200* inner;
};

struct SrcTable_140744200 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_140744200* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x140744200
    void ForEachImpl_140744200(DstWrap_140744200* dst);
};

void SrcTable_140744200::ForEachImpl_140744200(DstWrap_140744200* dst)
{
    Entry_140744200* cur = NULL;
    Entry_140744200* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_140744200* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_140744200

// @f4 0x140744310
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1505
namespace f4m_140744320 {
extern "C" {
    void BSCRC32_GenerateCRC(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_4(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const uint32_t* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_4(void* tbl);
}

struct Entry_140744320 {
    uint32_t key;
    uint32_t val;
    Entry_140744320* next;
};

struct Table_140744320 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_140744320* entries;

    void InsertOrGrow(const uint32_t& k, const uint32_t& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_4(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_4(this);
            } while (!BSTScatterTableKernel_SetAt_4(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_140744320 {
    uint64_t pad0;
    Table_140744320 tbl;
};

struct DstWrap_140744320 {
    Outer_140744320* inner;
};


struct SrcTable_140744320 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_140744320* entries;

    // src: reasoned name
    void ScatterTable_CopyTo_140744320(DstWrap_140744320* dst);
};


// Copies all occupied 16-byte scatter-table entries into a destination wrapper table.
void SrcTable_140744320::ScatterTable_CopyTo_140744320(DstWrap_140744320* dst)
{
    Entry_140744320* cur = NULL;
    Entry_140744320* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_140744320* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_140744320

// @f4 0x140744430
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_140744440 {
struct EntryValue;
struct EntryVisitor;

struct Entry {
    uint32_t key;
    EntryValue* value;
    Entry* next;
};

struct EntryIterator {
    Entry* current;
    Entry* end;

    void SkipEmpty() {
        bool found = false;
        while (!found && current < end) {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance() {
        do {
            ++current;
        } while (current < end && !current->next);
    }
};

struct EntryTable {
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    EntryIterator Begin() const {
        EntryIterator iterator = { 0, 0 };
        if (entries) {
            iterator.current = entries;
            iterator.end = entries + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    Entry* End() const {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ForEachImpl_4(EntryVisitor* visitor);
};

extern uint32_t lambda_5553ead6_op_call(EntryVisitor* visitor, uint32_t key, EntryValue* value);

void EntryTable::BSTScatterTableBase_ForEachImpl_4(EntryVisitor* visitor) {
    EntryIterator iterator = Begin();
    Entry* end = End();
    uint32_t status = 1;
    for (; iterator.current != end; iterator.Advance()) {
        if (status != 1)
            break;
        status = lambda_5553ead6_op_call(visitor, iterator.current->key, iterator.current->value);
    }
}
}   // namespace f4m_140744440

// @f4 0x1407444d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<   bstscattertable.h:1505
namespace f4m_1407444e0 {
struct Entry
{
    uint16_t key;
    void* value;
    Entry* next;
};

struct Iterator
{
    const Entry* current;
    const Entry* limit;

    void Advance()
    {
        do
        {
            ++current;
        } while (current < limit && !current->next);
    }
};

struct EntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;

    Iterator Begin() const
    {
        Iterator iterator = {0, 0};
        if (entries)
        {
            iterator.current = entries;
            iterator.limit = entries + capacity;
            bool occupied = false;
            while (!occupied && iterator.current < iterator.limit)
            {
                if (iterator.current->next)
                {
                    occupied = true;
                }
                else
                {
                    ++iterator.current;
                }
            }
        }
        return iterator;
    }

    const Entry* End() const
    {
        const Entry* end = 0;
        if (entries)
        {
            end = entries + capacity;
        }
        return end;
    }
};

struct EntryCopyVisitor;
enum VisitResult
{
    Continue = 1
};

VisitResult lambda_8ece5a94_op_call(EntryCopyVisitor* visitor, uint16_t key, void* const& value);

VisitResult BSTScatterTableBase_ForEachImpl_5(const EntryTable* table, EntryCopyVisitor* visitor)
{
    Iterator iterator = table->Begin();
    const Entry* end = table->End();
    VisitResult result = Continue;
    for (; iterator.current != end && result == Continue; iterator.Advance())
    {
        result = lambda_8ece5a94_op_call(visitor, iterator.current->key, iterator.current->value);
    }
    return result;
}
}   // namespace f4m_1407444e0

// @f4 0x140744570
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_140744580 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_fcdff03b_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_6(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_fcdff03b_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140744580

// @f4 0x140744610
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1505
namespace f4m_140744620 {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_5(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_5(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_3(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        BSCRC32_GenerateCRC(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_5(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_5(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace f4m_140744620

// @f4 0x140744720
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:962
namespace f4m_140744730 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_KillTable(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                fn(table, table + 2);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 16;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140744730

// @f4 0x1407447e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:438
namespace f4m_1407447f0 {
struct ScatterEntry_1407447f0 {
    uint16_t key;
    uint16_t value;
    ScatterEntry_1407447f0* next;

    void Set(const uint16_t& newKey, const uint16_t& newValue, ScatterEntry_1407447f0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1407447f0;
extern ScatterEntry_1407447f0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1407447f0* table, ScatterEntry_1407447f0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_1407447f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1407447f0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1407447f0* entries, uint32_t hash, const uint16_t* key, const uint16_t* value);
};

bool ScatterTable_1407447f0::InsertEntry(ScatterEntry_1407447f0* entries, uint32_t hash, const uint16_t* key, const uint16_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1407447f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1407447f0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1407447f0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1407447f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1407447f0), entry, sizeof(ScatterEntry_1407447f0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407447f0

// @f4 0x140744970
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocato   bstscattertable.h:438
namespace f4m_140744980 {
struct NiObj_140744980 {
    virtual ~NiObj_140744980();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140744980 {
    NiObj_140744980* ptr;

    __forceinline NiPtr_140744980& operator=(const NiPtr_140744980& other) {
        NiObj_140744980* old = ptr;
        NiObj_140744980* p = other.ptr;
        if (old != p) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_140744980(const NiPtr_140744980& other) : ptr(other.ptr) {
        NiObj_140744980* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_140744980 {
    uint16_t key;
    NiPtr_140744980 value;
    ScatterEntry_140744980* next;
    ScatterEntry_140744980(const uint16_t& newKey, const NiPtr_140744980& newValue, ScatterEntry_140744980* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140744980;
extern ScatterEntry_140744980* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140744980* table, ScatterEntry_140744980* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140744980 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140744980* sentinel;
    bool SetAt(ScatterEntry_140744980* entries, uint32_t hash, const uint16_t* key, const NiPtr_140744980* value);
};

// src: PC_PDB_2019 0x140744980
bool ScatterTable_140744980::SetAt(ScatterEntry_140744980* entries, uint32_t hash, const uint16_t* key, const NiPtr_140744980* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140744980* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140744980(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140744980* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140744980* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140744980* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140744980(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140744980), entry, sizeof(ScatterEntry_140744980));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140744980(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140744980

// @f4 0x140744b40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:438
namespace f4m_140744b50 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140744b50

// @f4 0x140744cb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1058
namespace f4m_140744cc0 {
extern "C" void BSCRC32_GenerateCRC(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt_3(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash_3(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl(void* self, void* a, void* b, void* c)
{
    uint32_t local;
    BSCRC32_GenerateCRC(&local, *reinterpret_cast<uint16_t*>(a), 0);
    uint32_t r14d = local;
    while (!BSTScatterTableKernel_SetAt_3(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, a, b, c)) {
        BSTScatterTableBase_Rehash_3(self);
    }
}
}   // namespace f4m_140744cc0

// @f4 0x140744d40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<   bstscattertable.h:1058
namespace f4m_140744d50 {
struct TableValue;
struct InsertPolicy;

struct ScatterEntry
{
    uint16_t key;
    TableValue* value;
    ScatterEntry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ScatterEntry* end;
    void* allocator;
    ScatterEntry* buckets;

    bool BSTScatterTableKernel_SetAt_2(ScatterEntry* storage, uint32_t hash, const uint16_t& key,
                       const InsertPolicy& policy, TableValue* const& value);
    void BSTScatterTableBase_Rehash_2();
    bool BSTScatterTableBase_SetAtImpl_2(const uint16_t& key, const InsertPolicy& policy, TableValue* const& value);
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl_2(const uint16_t& key, const InsertPolicy& policy, TableValue* const& value)
{
    uint32_t hashResult;
    BSCRC32_GenerateCRC(&hashResult, key, 0);
    const uint32_t hash = hashResult;

    bool inserted = BSTScatterTableKernel_SetAt_2(buckets, hash, key, policy, value);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_2();
        inserted = BSTScatterTableKernel_SetAt_2(buckets, hash, key, policy, value);
    }
    return inserted;
}
}   // namespace f4m_140744d50

// @f4 0x140744dd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1058
namespace f4m_140744de0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140744de0

// @f4 0x140744e70
// BSTArray<unsigned short,BSTArrayHeapAllocator>::BSTArray<unsigned short,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140744e80 {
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
}   // namespace f4m_140744e80

// @f4 0x140744e90
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140744ea0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140744ea0

// @f4 0x1407450a0
// ConcreteFormFactory<NavMesh,76>::ConcreteFormFactory<NavMesh,76>   tesform.h:206
namespace f4m_1407450b0 {
class TESForm;
class NavMesh;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<NavMesh, 76>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(76, this);
}
}   // namespace f4m_1407450b0

// @f4 0x140745380
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140745390 {
struct BSNavmeshInfo;  // BSNavmeshInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshInfoPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140745390

// @f4 0x1407454b0
// ConcreteFormFactory<NavMesh,76>::~ConcreteFormFactory<NavMesh,76>   tesform.h:207
namespace f4m_1407454c0 {
class TESForm;
class NavMesh;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<NavMesh, 76>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(76);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1407454c0

// @f4 0x1407455a0
// BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1407455b0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1407455b0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1407455b0 {
    RefCounted1407455b0* object;

    SmartPointer1407455b0* BSTSmartPointer_op_assign(const SmartPointer1407455b0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1407455b0* SmartPointer1407455b0::BSTSmartPointer_op_assign(const SmartPointer1407455b0& other)
{
    RefCounted1407455b0* newObject = other.object;
    RefCounted1407455b0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1407455b0

// @f4 0x1407455e0
// BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1407455f0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1407455f0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1407455f0 {
    RefCounted1407455f0* object;

    SmartPointer1407455f0* BSTSmartPointer_op_assign_2(const SmartPointer1407455f0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1407455f0* SmartPointer1407455f0::BSTSmartPointer_op_assign_2(const SmartPointer1407455f0& other)
{
    RefCounted1407455f0* newObject = other.object;
    RefCounted1407455f0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1407455f0

// @f4 0x140745620
// BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140745630 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_3(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_3(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140745630

// @f4 0x140745660
// NiPointer<BSNavmeshObstacleData>::operator=   nismartpointer.h:143
namespace f4m_140745670 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140745670

// @f4 0x1407456a0
// NiPointer<BSNavmeshObstacleUndoData>::operator=   nismartpointer.h:143
namespace f4m_1407456b0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_2(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1407456b0

// @f4 0x1407456e0
// BSNavmeshClosedDoorInfo::operator=   bsnavmeshportal.h:293
namespace f4m_1407456f0 {
struct RefCounted_1407456f0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_1407456f0 {
    RefCounted_1407456f0* ptr;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" Cls_1407456f0* BSNavmeshClosedDoorInfo_op_assign(Cls_1407456f0* self, Cls_1407456f0* other)
{
    RefCounted_1407456f0* rax = other->ptr;
    RefCounted_1407456f0* rcx = self->ptr;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                typedef void (*Fn)(RefCounted_1407456f0*, int);
                reinterpret_cast<Fn>(rcx->vtable[0])(rcx, 1);
            }
        }
    }
    self->unk08 = other->unk08;
    return self;
}
}   // namespace f4m_1407456f0

// @f4 0x140745760
// BSNavmeshTriangleDoorPortal::operator=   bsnavmeshportal.h:232
namespace f4m_140745770 {
struct RefCounted_1407456f0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_1407456f0 {
    RefCounted_1407456f0* ptr;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" Cls_1407456f0* BSNavmeshTriangleDoorPortal_op_assign(Cls_1407456f0* self, Cls_1407456f0* other)
{
    RefCounted_1407456f0* rax = other->ptr;
    RefCounted_1407456f0* rcx = self->ptr;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                typedef void (*Fn)(RefCounted_1407456f0*, int);
                reinterpret_cast<Fn>(rcx->vtable[0])(rcx, 1);
            }
        }
    }
    self->unk08 = other->unk08;
    return self;
}
}   // namespace f4m_140745770

// @f4 0x140745c10
// BSTHashMapBase<BSTHashMapTraits<unsigned short,unsigned short,BSTDefaultScatterTable<unsigned short,unsigned short> > >::CopyKV<BSTHashMapTraits<unsigned short,unsigned short,BSTDefaultScatterTable<un   bsthashmap.h:435
namespace f4m_140745c20 {
void BSTScatterTableBase_SetAtImpl_4(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_4(v1);
    return 1;
}
}   // namespace f4m_140745c20

// @f4 0x140745c30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTDefaultScatterTable<unsigned int,unsigned int> > >::CopyKV<BSTHashMapTraits<unsigned int,unsigned int,BSTDefaultScatterTable<unsigned int,u   bsthashmap.h:435
namespace f4m_140745c40 {
void BSTScatterTableBase_SetAtImpl_5(void*);

int BSTHashMapBase_CopyKV_op_call_2(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_5(v1);
    return 1;
}
}   // namespace f4m_140745c40

// @f4 0x140745c50
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::CopyValues<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocato   bstset.h:171
namespace f4m_140745c60 {
void BSTScatterTableBase_SetAtImpl_6(void* apThis, void* apA, void* apB);

int BSTSetBase_CopyValues_op_call(char** apThis, void* apA)
{
	BSTScatterTableBase_SetAtImpl_6(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace f4m_140745c60

// @f4 0x140745c70
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,   bstset.h:155
namespace f4m_140745c80 {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_6(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_op_call(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_6(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace f4m_140745c80

// @f4 0x140745ca0
// `anonymous namespace'::Transformer::operator()   navmesh.cpp:73
namespace f4m_140745cb0 {
struct Vec3_140745cb0 {
    float x, y, z;
    Vec3_140745cb0() {}
    Vec3_140745cb0(const Vec3_140745cb0& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Scaled_140745cb0 {
    char pad[0x30];
    float body[3];
    float scale;
};

void NiMatrix3_TransformVertices(Scaled_140745cb0* obj, float* body, int flag, Vec3_140745cb0* scaled, Vec3_140745cb0* original);

struct Ref_140745cb0 {
    Scaled_140745cb0* object;

    int Transformer_op_call(Vec3_140745cb0* v);
};

int Ref_140745cb0::Transformer_op_call(Vec3_140745cb0* v)
{
    Scaled_140745cb0* obj = object;
    Vec3_140745cb0 scaled(*v);
    float scale = obj->scale;
    scaled.x *= scale;
    scaled.y *= scale;
    scaled.z *= scale;
    NiMatrix3_TransformVertices(obj, obj->body, 1, &scaled, v);
    return 1;
}
}   // namespace f4m_140745cb0

// @f4 0x140745d30
// BSTScatterTableEntry<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140745d40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140745d40

// @f4 0x140745d80
// ConcreteFormFactory<NavMesh,76>::`scalar deleting destructor'
namespace f4m_140745d90 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

// The vtable of ConcreteFormFactory<NavMesh, 76>.  src: RTTI
extern const void* DAT_142cfe818[];

// Clears the factory registered for a form type.
void IFormFactory_UnregisterFormFactory(uint8_t formType);

// The factory that makes NavMesh forms (form type 76).
struct NavMeshFormFactory {
    const void* const* vtable;  // 00

    NavMeshFormFactory* ConcreteFormFactory_scalar_deleting_destructor(uint32_t flags);
};

// The base factory destructor.
void IFormFactory_dtor(NavMeshFormFactory* factory);

// Deleting destructor: unregisters the NavMesh factory, runs the base destructor and frees the object when asked.
NavMeshFormFactory* NavMeshFormFactory::ConcreteFormFactory_scalar_deleting_destructor(uint32_t flags)
{
    vtable = DAT_142cfe818;
    IFormFactory_UnregisterFormFactory(76);
    IFormFactory_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140745d90

// @f4 0x140745df0
// NiPointer<BSNavmeshObstacleUndoData>::`scalar deleting destructor'
namespace f4m_140745e00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140745e00

// @f4 0x140745e60
// BSNavmeshClosedDoorInfo::`scalar deleting destructor'
namespace f4m_140745e70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSNavmeshClosedDoorInfo_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140745e70

// @f4 0x140745ed0
// BSNavmeshTriangleDoorPortal::`scalar deleting destructor'
namespace f4m_140745ee0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSNavmeshTriangleDoorPortal_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140745ee0

// @f4 0x140745f40
// NavMesh::`scalar deleting destructor'
namespace f4m_140745f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void NavMesh_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMesh_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NavMesh_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140745f50

// @f4 0x140745fe0
// BSTArray<unsigned short,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140745ff0 {
// The same machine code as BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::Add(hknpMotionPropertiesId&) (0x141d884b0); the declarations below are named after that copy's types.

// hknpMotionPropertiesId
struct HknpMotionPropertiesId {
    HknpMotionPropertiesId(const HknpMotionPropertiesId& other)
    {
        value0 = other.value0;
    }

    uint16_t value0;
};
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(const HknpMotionPropertiesId& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HknpMotionPropertiesIdArrayScrap::BSTArray_Add(const HknpMotionPropertiesId& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpMotionPropertiesId));
    if (index != (uint32_t)-1) {
        new (&static_cast<HknpMotionPropertiesId*>(data)[index]) HknpMotionPropertiesId(item);
    }
    return index;
}
}   // namespace f4m_140745ff0

// @f4 0x140746040
// BSTArray<unsigned short,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140746050 {
// An array of 16-bit numbers, laid out as the engine's dynamic array.
struct UInt16Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(const uint16_t& item);
};

// Appends the number and returns its index, or -1 when the array could not grow.
uint32_t UInt16Array::BSTArray_Add_2(const uint16_t& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(uint16_t));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<uint16_t*>(data)[index]) uint16_t(item);
    }
    return index;
}
}   // namespace f4m_140746050

// @f4 0x1407460a0
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407460b0 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned short u8;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned short u8;
	char pad0a[0x6];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add_3(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->u8 = (unsigned short)apArg1->u8;
	}
	}
	return v1;
}
}   // namespace f4m_1407460b0

// @f4 0x140746120
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140746130 {
// One stored element: two words, a half word and a byte.  src: reasoned name
struct Element {
    uint32_t field00;  // +0x00
    uint32_t field04;  // +0x04
    uint16_t field08;  // +0x08
    uint8_t  field0a;  // +0x0a
};

// The heap-backed array of elements.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Appends a copy of an element and returns its index, or -1 when the array
// cannot grow.  src: reasoned name
uint32_t AddElement(ElementArray* self, const Element* value)
{
    uint32_t capacity = self->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);

    uint32_t index = self->base.AddUninitialized(functor, capacity, sizeof(Element));

    if (index != 0xffffffff) {
        Element* element = (Element*)self->allocator.data + index;
        if (element != 0) {
            // The copy may alias the array's block, so the slot is taken again
            // from the allocator before the remaining fields are stored.
            Element* slot = (Element*)self->allocator.data + index;
            element->field00 = value->field00;
            slot->field04 = value->field04;
            slot->field08 = value->field08;
            slot->field0a = value->field0a;
        }
    }

    return index;
}
}   // namespace f4m_140746130

// @f4 0x1407461a0
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407461b0 {
// BSNavmeshTriangle
struct BSNavmeshTriangle {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
    uint32_t value5;
};

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmeshTriangle& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshTriangleArray::Add(const BSNavmeshTriangle& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshTriangle));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSNavmeshTriangle*>(data)[index]) BSNavmeshTriangle(item);
    }
    return index;
}
}   // namespace f4m_1407461b0

// @f4 0x140746230
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140746240 {
// BSNavmeshTriangleDoorPortal's door smart pointer target.  // src: PDB 1.10.155
struct DoorPortalTarget
{
    char pad[8];
    volatile long refCount; // +0x08 BSIntrusiveRefCounted
};

// BSNavmeshTriangleDoorPortal  // src: PDB 1.10.155
struct BSNavmeshTriangleDoorPortal
{
    DoorPortalTarget* spDoor;      // +0x00 NiPointer<...>::pPtr
    uint16_t iOwningTriangleIndex; // +0x08
};

// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct DoorPortalArray
{
    BSNavmeshTriangleDoorPortal* buffer; // +0x00 pBuffer
    uint32_t allocSize;                  // +0x08 iAllocSize
    uint32_t pad;                        // +0x0c
    BSTArrayBase base;                   // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    DoorPortalArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_4(DoorPortalArray* array, const BSNavmeshTriangleDoorPortal* value)
{
    HeapAllocatorFunctor functor;
    functor.vftable = &DAT_142c4a948;
    functor.owner = array;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocSize, 0x10u);
    if (index != 0xFFFFFFFFu)
    {
        if (BSNavmeshTriangleDoorPortal* dest = &array->buffer[index])
        {
            dest->spDoor = value->spDoor;
            if (value->spDoor != nullptr)
                _InterlockedIncrement(&value->spDoor->refCount);
            dest->iOwningTriangleIndex = value->iOwningTriangleIndex;
        }
    }
    return index;
}
}   // namespace f4m_140746240

// @f4 0x1407462b0
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407462c0 {
// BSNavmeshVertex
struct BSNavmeshVertex {
    BSNavmeshVertex(const BSNavmeshVertex& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmeshVertex& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshVertexArray::Add(const BSNavmeshVertex& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshVertex));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSNavmeshVertex*>(data)[index]) BSNavmeshVertex(item);
    }
    return index;
}
}   // namespace f4m_1407462c0

// @f4 0x140746330
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140746340 {
// BSNavmeshWaypoint
struct BSNavmeshWaypoint {
    BSNavmeshWaypoint(const BSNavmeshWaypoint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint16_t value3;
    uint32_t value4;
};

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmeshWaypoint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshWaypointArray::Add(const BSNavmeshWaypoint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshWaypoint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSNavmeshWaypoint*>(data)[index]) BSNavmeshWaypoint(item);
    }
    return index;
}
}   // namespace f4m_140746340

// @f4 0x1407463c0
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407463d0 {
// BSNavmesh::DisabledLink
struct BSNavmesh_DisabledLink {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSNavmesh_DisabledLink& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmesh_DisabledLinkArray::Add(const BSNavmesh_DisabledLink& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmesh_DisabledLink));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSNavmesh_DisabledLink*>(data)[index]) BSNavmesh_DisabledLink(item);
    }
    return index;
}
}   // namespace f4m_1407463d0

// @f4 0x140746440
// BSTArray<NavMeshWarningData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140746450 {
// NavMeshWarningData
struct NavMeshWarningData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NavMeshWarningData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NavMeshWarningDataArray::Add(const NavMeshWarningData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMeshWarningData));
    if (index != (uint32_t)-1) {
        new (&static_cast<NavMeshWarningData*>(data)[index]) NavMeshWarningData(item);
    }
    return index;
}
}   // namespace f4m_140746450

// @f4 0x1407464c0
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407464d0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class BSNavmeshObstacleUndoData : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>
struct BSNavmeshObstacleUndoDataNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSNavmeshObstacleUndoData>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSNavmeshObstacleUndoDataNiPtrArray::Add(const NiPointer<BSNavmeshObstacleUndoData>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSNavmeshObstacleUndoData>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSNavmeshObstacleUndoData>*>(data)[index]) NiPointer<BSNavmeshObstacleUndoData>(item);
    }
    return index;
}
}   // namespace f4m_1407464d0

// @f4 0x140746530
// BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140746540 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140746540

// @f4 0x140746590
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1407465a0 {
extern "C" void* BSTObjectArena_Reserve(void* self);

struct FUN_1407465a0_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct RefCounted_1407465a0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add(FUN_1407465a0_Struct* self, void** value)
{
    void* result = BSTObjectArena_Reserve(self);
    if (result != nullptr) {
        void* p = *value;
        *reinterpret_cast<void**>(result) = p;
        RefCounted_1407465a0* q = static_cast<RefCounted_1407465a0*>(*value);
        if (q != nullptr) {
            _InterlockedIncrement(&q->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace f4m_1407465a0

// @f4 0x1407465d0
// BSTArray<unsigned short,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407465e0 {
struct Ushort;  // ushort
class ScrapHeap;

// BSTArray<ushort, BSScrapArrayAllocator>
struct UshortArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UshortArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 2  /* sizeof(ushort) */);
}
}   // namespace f4m_1407465e0

// @f4 0x140746610
// BSTArray<unsigned short,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140746620 {
struct Ushort;  // ushort

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UshortArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 2  /* sizeof(ushort) */);
}
}   // namespace f4m_140746620

// @f4 0x140746650
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140746660 {
struct BSNavmeshClosedDoorInfo;  // BSNavmeshClosedDoorInfo

// BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>
struct BSNavmeshClosedDoorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshClosedDoorInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSNavmeshClosedDoorInfo) */);
}
}   // namespace f4m_140746660

// @f4 0x140746690
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407466a0 {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeExtraInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
}
}   // namespace f4m_1407466a0

// @f4 0x1407466d0
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407466e0 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshTriangleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSNavmeshTriangle) */);
}
}   // namespace f4m_1407466e0

// @f4 0x140746710
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140746720 {
struct BSNavmeshTriangleDoorPortal;  // BSNavmeshTriangleDoorPortal

// BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>
struct BSNavmeshTriangleDoorPortalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshTriangleDoorPortalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSNavmeshTriangleDoorPortal) */);
}
}   // namespace f4m_140746720

// @f4 0x140746750
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140746760 {
struct BSNavmeshVertex;  // BSNavmeshVertex

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshVertexArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSNavmeshVertex) */);
}
}   // namespace f4m_140746760

// @f4 0x140746790
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407467a0 {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshWaypointArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(BSNavmeshWaypoint) */);
}
}   // namespace f4m_1407467a0

// @f4 0x1407467d0
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407467e0 {
struct BSNavmesh_DisabledLink;  // BSNavmesh::DisabledLink

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmesh_DisabledLinkArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSNavmesh::DisabledLink) */);
}
}   // namespace f4m_1407467e0

// @f4 0x140746810
// BSTArray<NavMeshWarningData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140746820 {
struct NavMeshWarningData;  // NavMeshWarningData

// BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>
struct NavMeshWarningDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshWarningDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(NavMeshWarningData) */);
}
}   // namespace f4m_140746820

// @f4 0x140746850
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140746860 {
struct NiPointerBSNavmeshObstacleUndoData;  // NiPointer<BSNavmeshObstacleUndoData>

// BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>
struct NiPointerBSNavmeshObstacleUndoDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSNavmeshObstacleUndoDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSNavmeshObstacleUndoData>) */);
}
}   // namespace f4m_140746860

// @f4 0x140746890
// BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407468a0 {
struct BSNavmeshCoverEdge;  // BSNavmeshCoverEdge

// BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>
struct BSNavmeshCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshCoverEdgeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSNavmeshCoverEdge) */);
}
}   // namespace f4m_1407468a0

// @f4 0x1407468d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1407468e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407468e0

// @f4 0x140746920
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140746930 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140746930

// @f4 0x140746970
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140746980 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140746980

// @f4 0x1407469c0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1407469d0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1407469d0

// @f4 0x140746af0
// BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140746b00 {
struct BSNavmeshInfo;  // BSNavmeshInfo

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshInfoPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746b00

// @f4 0x140746b20
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140746b30 {
class ArrayReferenceObject {
public:
    virtual ~ArrayReferenceObject();

    volatile long referenceCount;
};

struct ArrayReferenceEntry {
    ArrayReferenceObject* object;
    uint64_t associatedData;
};

struct ArrayReferenceStorage : BSTArrayHeapAllocator, BSTArrayBase {
    void ReleaseEntries(bool releaseStorage);
};

// src: REASONED releases stored references and optionally deallocates the backing storage.
void ArrayReferenceStorage::ReleaseEntries(bool releaseStorage) {
    auto entry = static_cast<ArrayReferenceEntry*>(data);
    if (entry) {
        const uint32_t count = size;
        if (count != 0) {
            for (size_t remaining = count; remaining != 0; --remaining, ++entry) {
                ArrayReferenceObject* object = entry->object;
                if (object && _InterlockedDecrement(&object->referenceCount) == 0) {
                    delete object;
                }
            }
        }
        if (releaseStorage) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746b30

// @f4 0x140746ba0
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140746bb0 {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshEdgeExtraInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746bb0

// @f4 0x140746bd0
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140746be0 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshTriangleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746be0

// @f4 0x140746c00
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140746c10 {
// Empties an array of navmesh door portals: each portal releases its door (the last reference deletes it), the block
// goes back to the heap when asked, and the count drops to zero. An array without a block is left alone.
// Names from the PDB (src: PDB 1.10.155): BSTArray::Clear and QBuffer, BSNavmeshTriangleDoorPortal with its members,
// BSTSmartPointer with pPtr and the intrusive reference-count policy, BSIntrusiveRefCounted with uiRefCount and DecRef;
// BSPathingDoor also from RTTI. BSTArrayHeapAllocator::Deallocate is bound by name. The array and the other types are
// private stand-ins over include/ BSTArray.h until include/ has them.

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// src: RTTI; base from PDB 1.10.155
class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();
};

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};

// src: PDB 1.10.155
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefManager<T>::Release(object);
    }

    T* pPtr;
};

// src: PDB 1.10.155 (members)
struct BSNavmeshTriangleDoorPortal
{
    BSTSmartPointer<BSPathingDoor> spDoor;
    uint16_t                       iOwningTriangleIndex;
};

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    T* QBuffer() { return static_cast<T*>(this->data); }

    void Clear(bool freeMemory);
};

template <>
void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::Clear(bool freeMemory)
{
    BSNavmeshTriangleDoorPortal* items = QBuffer();
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            items[i].~BSNavmeshTriangleDoorPortal();
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140746c10

// @f4 0x140746c80
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140746c90 {
struct BSNavmeshVertex;  // BSNavmeshVertex

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshVertexArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746c90

// @f4 0x140746cb0
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140746cc0 {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshWaypointArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746cc0

// @f4 0x140746ce0
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140746cf0 {
struct BSNavmesh_DisabledLink;  // BSNavmesh::DisabledLink

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmesh_DisabledLinkArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746cf0

// @f4 0x140746d10
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140746d20 {
struct RefBase_140746d20 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140746d20 {
    RefBase_140746d20* obj;
};
struct Elem16_140746d20 {
    RefBase_140746d20* obj;
    uint64_t unk08;
};

struct ScrapArr_140746d20 {
    Elem8_140746d20* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140746d20::BSTArray_Clear(bool freeMem) {
    Elem8_140746d20* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746d20

// @f4 0x140746d90
// BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140746da0 {
struct BSNavmeshCoverEdge;  // BSNavmeshCoverEdge

// BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>
struct BSNavmeshCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshCoverEdgeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140746da0

// @f4 0x140746e60
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140746e70 {
struct BSNavmeshClosedDoorInfo
{
    uint64_t unk00;
    unsigned short unk08;     // 0x08: 0xffff when not set

    BSNavmeshClosedDoorInfo() : unk00(0), unk08(0xffff) {}
};

struct ClosedDoorArrayData
{
    BSNavmeshClosedDoorInfo* items;     // 0x00
};

// Builds new entries in place; called by BSTArray<BSNavmeshClosedDoorInfo>::SetSize when the array grows.
void BSTArray_ConstructDefaultItems(ClosedDoorArrayData* doors, unsigned int first, unsigned int count)
{
    BSNavmeshClosedDoorInfo* door = doors->items + first;
    for (unsigned int i = 0; i < count; ++i, ++door)
        new (door) BSNavmeshClosedDoorInfo();
}
}   // namespace f4m_140746e70

// @f4 0x140746ea0
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140746eb0 {
void BSTArray_ConstructDefaultItems_2(int64_t *argument1,uint64_t argument2,uint32_t argument3)



{

  uint8_t *destination1;

  uint32_t *destination2;

  uint64_t value3;

  

  destination2 = (uint32_t *)(*argument1 + (argument2 & 0xffffffff) * 0xc);

  if (argument3 != 0) {

    value3 = (uint64_t)argument3;

    destination1 = (uint8_t *)((int64_t)destination2 + 10);

    do {

      if (destination2 != (uint32_t *)0x0) {

        *(uint32_t *)(destination1 + -6) = 0;

        *(uint16_t *)(destination1 + -2) = 0xffff;

        *destination1 = 3;

        *destination2 = 0xffffffff;

      }

      destination2 = destination2 + 3;

      destination1 = destination1 + 0xc;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}
}   // namespace f4m_140746eb0

// @f4 0x140746ef0
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140746f00 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_3()
{
}
}   // namespace f4m_140746f00

// @f4 0x140746f00
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140746f10 {
// BSNavmeshTriangleDoorPortal  // src: PDB 1.10.155
struct BSNavmeshTriangleDoorPortal
{
    void* spDoor;                   // src: PDB 1.10.155
    uint16_t iOwningTriangleIndex;  // src: PDB 1.10.155
};

// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct DoorPortalArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PDB 1.10.155
    void BSTArray_ConstructDefaultItems_4(unsigned int aiStartIndex, unsigned int aiCount);
};

void DoorPortalArray::BSTArray_ConstructDefaultItems_4(unsigned int aiStartIndex, unsigned int aiCount)
{
    BSNavmeshTriangleDoorPortal* items = (BSNavmeshTriangleDoorPortal*)data + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            if (items != nullptr)
            {
                items->spDoor = nullptr;
                items->iOwningTriangleIndex = (uint16_t)0xFFFF;
            }
            ++items;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace f4m_140746f10

// @f4 0x140746f40
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140746f50 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_5()
{
}
}   // namespace f4m_140746f50

// @f4 0x140746f50
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140746f60 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_6()
{
}
}   // namespace f4m_140746f60

// @f4 0x140746f60
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140746f70 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_7()
{
}
}   // namespace f4m_140746f70

// @f4 0x140746f70
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140746f80 {
// BSTArray_ConstructDefaultItems_8: fills a run of slots of an array of object pointers with empty pointers, building each in place. The
// pointer and the array are private stand-ins in own words.

struct ObjectPointer
{
    ObjectPointer() : object(0) {}

    void* object;
};

struct PointerArray
{
    void BSTArray_ConstructDefaultItems_8(uint32_t start, uint32_t count);

    ObjectPointer* entries;
};

void PointerArray::BSTArray_ConstructDefaultItems_8(uint32_t start, uint32_t count)
{
    ObjectPointer* slot = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        new (&slot[i]) ObjectPointer();
}
}   // namespace f4m_140746f80

// @f4 0x140746fa0
// BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140746fb0 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_9()
{
}
}   // namespace f4m_140746fb0

// @f4 0x140746fb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:209
namespace f4m_140746fc0 {
struct FUN_140746fc0_Target
{
    uint16_t unk00;
    uint16_t unk02;
    uint64_t unk08;
};

extern "C" void BSTScatterTableKernel_ConstructEntry(FUN_140746fc0_Target* self, uint64_t val_rdx, uint16_t* val_r8, uint16_t* val_r9)
{
    if (self != nullptr)
    {
        uint16_t r8_val = *val_r8;
        self->unk00 = r8_val;
        uint16_t r9_val = *val_r9;
        self->unk08 = val_rdx;
        self->unk02 = r9_val;
    }
}
}   // namespace f4m_140746fc0

// @f4 0x140746fd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocato   bstscattertable.h:209
namespace f4m_140746fe0 {
struct RefCounted
{
    uint8_t unknown000[8];
    long unknown008;
};

struct Target
{
    uint16_t unknown000;
    uint8_t unknown002[6];
    RefCounted* unknown008;
    void* unknown010;
};

void BSTScatterTableKernel_ConstructEntry_2(Target* object, void* owner, const uint16_t* value, RefCounted* const* shared)
{
    if (object != nullptr)
    {
        object->unknown000 = *value;
        object->unknown008 = *shared;
        RefCounted* current = *shared;
        if (current != nullptr)
            _InterlockedIncrement(&current->unknown008);
        object->unknown008 = current;
        object->unknown010 = owner;
    }
}
}   // namespace f4m_140746fe0

// @f4 0x140747000
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:209
namespace f4m_140747010 {
void BSTScatterTableKernel_ConstructEntry_3(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140747010

// @f4 0x140747020
// ConcreteFormFactory<NavMesh,76>::Create   tesform.h:210
namespace f4m_140747030 {
extern uint8_t DAT_142c85ec0[];
extern uint8_t DAT_142cfe548[];
extern uint8_t DAT_142cfe7c0[];
extern uint8_t DAT_142cfe7d8[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void TESForm_ctor(uint64_t);
void BSNavmesh_ctor(uint64_t);

uint64_t * ConcreteFormFactory_Create(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0x230),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    TESForm_ctor((uint64_t)(destination1));
    destination1[4] = (uint64_t)DAT_142c85ec0;
    BSNavmesh_ctor((uint64_t)(destination1 + 5));
    *(uint8_t *)((int64_t)destination1 + 0x1a) = 0x4c;
    *destination1 = (uint64_t)DAT_142cfe548;
    destination1[4] = (uint64_t)DAT_142cfe7c0;
    destination1[5] = (uint64_t)DAT_142cfe7d8;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_140747030

// @f4 0x1407470c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1407470d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407470d0

// @f4 0x140747100
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140747110 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140747110

// @f4 0x140747140
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140747150 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140747150

// @f4 0x1407471a0
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1407471b0 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct RefSlot_1407471b0
{
    RefCountedObject* object;
    uint64_t unk08;
};

struct SlotArray_1407471b0
{
    RefSlot_1407471b0* slots;
};

void BSTArray_DestructItems(SlotArray_1407471b0* array, uint32_t index, uint32_t count)
{
    RefSlot_1407471b0* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot->object;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}
}   // namespace f4m_1407471b0

// @f4 0x140747210
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140747220 {
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    T* ptr;
};

struct BSNavmeshTriangleDoorPortal {
    BSTSmartPointer<BSPathingDoor> door;
    unsigned short owningTriangleIndex;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140747220
void BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSNavmeshTriangleDoorPortal* first = static_cast<BSNavmeshTriangleDoorPortal*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BSNavmeshTriangleDoorPortal();
}
}   // namespace f4m_140747220

// @f4 0x140747290
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1407472a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407472a0

// @f4 0x140747480
// ConcreteFormFactory<NavMesh,76>::GetFormID   tesform.h:219
namespace f4m_140747490 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class NavMesh;

const ENUM_FORM_ID kNAVM = static_cast<ENUM_FORM_ID>(0x4C);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<NavMesh, kNAVM>*)
{
    return kNAVM;
}
}   // namespace f4m_140747490

// @f4 0x140747490
// ConcreteFormFactory<NavMesh,76>::GetFormName   tesform.h:215
namespace f4m_1407474a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1407474a0

// @f4 0x1407474a0
// NavMeshInfo::GetNavMesh   navmeshinfo.h:79
namespace f4m_1407474b0 {
struct Cls_1407474b0 {
    uint8_t unk00[0x40];
    void* ptr40;
};

struct Ref_1407474b0 {
    void* vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" bool NavMeshInfo_GetNavMesh(Cls_1407474b0* self, void** slot)
{
    void* raw = self->ptr40;
    void* obj;
    if (raw != nullptr) {
        obj = static_cast<uint8_t*>(raw) - 0x28;
    } else {
        obj = nullptr;
    }
    void* old = *slot;
    if (obj != old) {
        if (obj != nullptr) {
            _InterlockedIncrement(&static_cast<Ref_1407474b0*>(obj)->refCount);
        }
        *slot = obj;
        if (old != nullptr) {
            if (_InterlockedDecrement(&static_cast<Ref_1407474b0*>(old)->refCount) == 0) {
                void** vt = *static_cast<void***>(old);
                typedef void (*Fn)(void*, int);
                reinterpret_cast<Fn>(vt[0])(old, 1);
            }
        }
    }
    return self->ptr40 != nullptr;
}
}   // namespace f4m_1407474b0

// @f4 0x140747510
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:236
namespace f4m_140747520 {
struct HashEntry_140747520
{
    uint64_t value;     // 00
    HashEntry_140747520* next;    // 08
};

struct HashTable_140747520
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140747520* BSTScatterTableKernel_GetNewEntry(HashTable_140747520* table, HashEntry_140747520* entries)
{
    HashEntry_140747520* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140747520* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140747520

// @f4 0x140747560
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocato   bstscattertable.h:236
namespace f4m_140747570 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_2(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140747570

// @f4 0x1407475c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:236
namespace f4m_1407475d0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_3(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407475d0

// @f4 0x140747870
// BSTArray<unsigned short,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140747880 {
struct Ushort;  // ushort

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UshortArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 2  /* sizeof(ushort) */);
}
}   // namespace f4m_140747880

// @f4 0x1407478a0
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407478b0 {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshEdgeExtraInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
}
}   // namespace f4m_1407478b0

// @f4 0x1407478d0
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407478e0 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshTriangleArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BSNavmeshTriangle) */);
}
}   // namespace f4m_1407478e0

// @f4 0x140747900
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140747910 {
struct BSNavmeshTriangleDoorPortal;  // BSNavmeshTriangleDoorPortal

// BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>
struct BSNavmeshTriangleDoorPortalArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshTriangleDoorPortalArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSNavmeshTriangleDoorPortal) */);
}
}   // namespace f4m_140747910

// @f4 0x140747930
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:148
namespace f4m_140747940 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140747940

// @f4 0x140747940
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_140747950 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140747950

// @f4 0x140747950
// BSNavmeshInfo::QAdjacentMesh   bsnavmeshinfo.h:116
namespace f4m_140747960 {
struct IndexedTable_140747960
{
    char pad00[0x18];
    uint32_t* first;      
    uint32_t* second;     
    char pad28[0x08];
    uint32_t secondCount; 
    char pad34[0x06];
    uint16_t firstCount;  
};

uint32_t BSNavmeshInfo_QAdjacentMesh(IndexedTable_140747960* table, uint16_t index)
{
    uint16_t firstCount = table->firstCount;
    if (index < firstCount)
    {
        uint32_t* first = table->first;
        if (first != 0)
            return first[index];
    }
    else
    {
        uint16_t secondIndex = (uint16_t)(index - firstCount);
        if (secondIndex < table->secondCount)
            return table->second[secondIndex];
    }
    return 0;
}
}   // namespace f4m_140747960

// @f4 0x140747990
// BSNavmeshInfo::QAdjacentMeshCount   bsnavmeshinfo.h:112
namespace f4m_1407479a0 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned short u30;
	char pad32[0x8];
	unsigned short u3a;
};



unsigned int BSNavmeshInfo_QAdjacentMeshCount(Object* apThis)
{

	return apThis->u3a + apThis->u30;
}
}   // namespace f4m_1407479a0

// @f4 0x1407479a0
// BSTArray<unsigned short,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1407479b0 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_1407479b0 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t BSTArray_QAllocSize(UnkHolder_1407479b0* self) {
    return self->unk08;
}
}   // namespace f4m_1407479b0

// @f4 0x1407479b0
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1407479c0 {
struct Object_1407479c0
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSTArray_QAllocSize_2(const Object_1407479c0* object)
{
    return object->value;
}
}   // namespace f4m_1407479c0

// @f4 0x1407479c0
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1407479d0 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_1407479d0 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t BSTArray_QAllocSize_3(UnkHolder_1407479d0* self) {
    return self->unk08;
}
}   // namespace f4m_1407479d0

// @f4 0x1407479d0
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1407479e0 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_1407479e0 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t BSTArray_QAllocSize_4(UnkHolder_1407479e0* self) {
    return self->unk08;
}
}   // namespace f4m_1407479e0

// @f4 0x1407479e0
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1407479f0 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_1407479f0 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t BSTArray_QAllocSize_5(UnkHolder_1407479f0* self) {
    return self->unk08;
}
}   // namespace f4m_1407479f0

// @f4 0x1407479f0
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_140747a00 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_140747a00 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t BSTArray_QAllocSize_6(UnkHolder_140747a00* self) {
    return self->unk08;
}
}   // namespace f4m_140747a00

// @f4 0x140747a00
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_140747a10 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_140747a10 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t BSTArray_QAllocSize_7(UnkHolder_140747a10* self) {
    return self->unk08;
}
}   // namespace f4m_140747a10

// @f4 0x140747a10
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_140747a20 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_140747a20 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t BSTArray_QAllocSize_8(UnkHolder_140747a20* self) {
    return self->unk08;
}
}   // namespace f4m_140747a20

// @f4 0x140747a20
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_140747a30 {
// Reads the word at offset 8 of the object.
// src: reasoned name from the field offset it reads
int BSTArray_QAllocSize_9(int* object)
{
    return object[2];
}
}   // namespace f4m_140747a30

// @f4 0x140747a30
// BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_140747a40 {
// Stand-in for the object whose 32-bit field at 0x08 is read.
struct UnkHolder_140747a40 {
    uint64_t unk00;
    int32_t unk08;
};

int32_t BSTArray_QAllocSize_10(UnkHolder_140747a40* self) {
    return self->unk08;
}
}   // namespace f4m_140747a40

// @f4 0x140747a40
// BSNavmeshInfo::QConnectedDoorCount   bsnavmeshinfo.h:138
namespace f4m_140747a50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
};

unsigned int BSNavmeshInfo_QConnectedDoorCount(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_140747a50

// @f4 0x140747a50
// NavMeshInfo::QHasMesh   navmeshinfo.h:56
namespace f4m_140747a60 {
// NavMeshInfo_QHasMesh: whether the pointer at +0x40 is set.
// src: reasoned (name unknown)
struct Object_140747a60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    void*    value;  // 40

    bool NavMeshInfo_QHasMesh();
};

bool Object_140747a60::NavMeshInfo_QHasMesh()
{
    return value != 0;
}
}   // namespace f4m_140747a60

// @f4 0x140747a60
// BSTSingletonExplicit<BSNavmeshInfoMap>::QInstance   bstsingleton.h:336
namespace f4m_140747a70 {
extern void* DAT_145a05f90;

void* BSTSingletonExplicit_QInstance()
{
    return DAT_145a05f90;
}
}   // namespace f4m_140747a70

// @f4 0x140747a70
// BSTScatterTableDefaultKVStorage<unsigned short,unsigned short>::QKey   bstscattertable.h:1615
namespace f4m_140747a80 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey(void* object) {
    return object;
}
}   // namespace f4m_140747a80

// @f4 0x140747a80
// BSTScatterTableDefaultKVStorage<unsigned short,NiPointer<BSNavmeshObstacleData> >::QKey   bstscattertable.h:1615
namespace f4m_140747a90 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* object) {
    return object;
}
}   // namespace f4m_140747a90

// @f4 0x140747a90
// BSTScatterTableDefaultKVStorage<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_140747aa0 {
// Returns the object it is given unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* self)
{
    return self;
}
}   // namespace f4m_140747aa0

// @f4 0x140747aa0
// BSTScatterTableEntry<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140747ab0 {
// Returns the object pointer it is given.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140747ab0

// @f4 0x140747ab0
// BSTScatterTableEntry<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140747ac0 {
// Returns the object it is given unchanged.
void* BSTScatterTableEntry_QKey_2(void* self)
{
    return self;
}
}   // namespace f4m_140747ac0

// @f4 0x140747ac0
// BSTScatterTableEntry<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140747ad0 {
// Returns the object pointer it is given.
void* BSTScatterTableEntry_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_140747ad0

// @f4 0x140747ad0
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_140747ae0 {
// An object with a 32-bit field at 0x38; the words below it are not read here.
struct Word38Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t word38;   // 0x38
};

// Reads the object's 32-bit field at 0x38.
uint32_t BSTObjectArena_QSize(Word38Holder* target)
{
    return target->word38;
}
}   // namespace f4m_140747ae0

// @f4 0x140747ae0
// BSTScatterTableDefaultKVStorage<unsigned short,unsigned short>::QValue   bstscattertable.h:1616
namespace f4m_140747af0 {
struct UnkObject {
    uint16_t unk00;
    uint8_t unk02;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk02;
}
}   // namespace f4m_140747af0

// @f4 0x140747af0
// BSTScatterTableDefaultKVStorage<unsigned short,NiPointer<BSNavmeshObstacleData> >::QValue   bstscattertable.h:1616
namespace f4m_140747b00 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* BSTScatterTableDefaultKVStorage_QValue_2(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_140747b00

// @f4 0x140747b00
// BSTScatterTableDefaultKVStorage<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_140747b10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140747b10

// @f4 0x140747b10
// BSTScatterTableEntry<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140747b20 {
struct UnkObject {
    uint16_t unk00;
    uint8_t unk02;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk02;
}
}   // namespace f4m_140747b20

// @f4 0x140747b20
// BSTScatterTableEntry<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140747b30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140747b30

// @f4 0x140747b30
// BSTScatterTableEntry<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140747b40 {
// An object whose word at 0x08 is handed out by address.
struct Word08Target
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

uint64_t* BSTScatterTableEntry_QValue_3(Word08Target* object)
{
    return &object->unk08;
}
}   // namespace f4m_140747b40

// @f4 0x140747b40
// BSTSingletonExplicit<BSNavmeshInfoMap>::QinstancePtr   bstsingleton.h:306
namespace f4m_140747b50 {
// src: reasoned name

extern unsigned char DAT_145a05f90[];

void* BSTSingletonExplicit_QinstancePtr()
{
    return DAT_145a05f90;
}
}   // namespace f4m_140747b50

// @f4 0x140747b50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:916
namespace f4m_140747b60 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140747b60
{
    unsigned short key;
    unsigned short pad02;
    unsigned int pad04;
    Entry_FUN_140747b60* next;
};

struct Table_FUN_140747b60
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140747b60* entries;
};

void BSTScatterTableKernel_SetAt_6(Table_FUN_140747b60* table, Entry_FUN_140747b60* entries, unsigned int hash, Entry_FUN_140747b60* source);

void BSTScatterTableBase_Rehash_3(Table_FUN_140747b60* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140747b60* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140747b60* entries = (Entry_FUN_140747b60*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140747b60), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140747b60* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_6(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140747b60

// @f4 0x140747c60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<   bstscattertable.h:916
namespace f4m_140747c70 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint16_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint16_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint16_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_7(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint16_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_7(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140747c70

// @f4 0x140747d70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:916
namespace f4m_140747d80 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_8(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_8(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140747d80

// @f4 0x140747ee0
// BSTHashMapBase<BSTHashMapTraits<unsigned short,unsigned short,BSTDefaultScatterTable<unsigned short,unsigned short> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140747ef0 {
struct Table_140747ef0
{
    char pad00[0x20];
    void* entries;                    // 0x20
};

struct Owner_140747ef0
{
    char pad00[8];
    Table_140747ef0 table;            // 0x08
};

struct Value_140747ef0
{
    void* data;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(Table_140747ef0* table, void* entries, uint32_t hash, const uint16_t* key, Value_140747ef0* value);

void* BSTHashMapBase_RemoveAt(Owner_140747ef0* self, const uint16_t* key, void* data)
{
    Table_140747ef0* table = &self->table;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    Value_140747ef0 value;
    value.data = data;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &value);
}
}   // namespace f4m_140747ef0

// @f4 0x140747f40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:681
namespace f4m_140747f50 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140747f50

// @f4 0x140747f70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1150
namespace f4m_140747f80 {
extern "C" void BSCRC32_GenerateCRC(void* out, uint32_t value, uint32_t zero);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void BSTScatterTableBase_RemoveAtImpl(void* self, uint16_t* key, void* value)
{
    uint32_t local40;
    void* local48;
    BSCRC32_GenerateCRC(&local40, *key, 0);
    uint32_t r8d = local40;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    local48 = value;
    BSTScatterTableKernel_ConditionalRemoveAt(self, rdx, r8d, key, &local48);
}
}   // namespace f4m_140747f80

// @f4 0x140747fd0
// BSTArray<unsigned short,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140747fe0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 2);
    array->elements.size -= count;
}
}   // namespace f4m_140747fe0

// @f4 0x140748030
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140748040 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 12);
    array->elements.size -= count;
}
}   // namespace f4m_140748040

// @f4 0x140748090
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1407480a0 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 24);
    array->elements.size -= count;
}
}   // namespace f4m_1407480a0

// @f4 0x1407480f0
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140748100 {
// BSTArray_RemoveFast_4: removes a run of 16-byte records from an array without keeping the order: each record in the run
// is destroyed (its counted pointer at +0 releases its object, the last release deletes it), the gap is filled from
// the end of the array (as many records as the run has, or the tail after it when that is shorter), and the size
// drops by the run's length. The array uses include/BSTArray.h; the record and the counted object are private
// stand-ins in own words.

struct CountedObject
{
    virtual ~CountedObject();

    long refCount;
};

// A pointer that holds one count of its object.
struct CountedPointer
{
    ~CountedPointer()
    {
        CountedObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    CountedObject* object;
};

struct CountedRecord
{
    CountedPointer pointer;
    uint8_t unknown008[0x8];
};

struct CountedRecordArray
{
    void BSTArray_RemoveFast_4(uint32_t index, uint32_t count);

    CountedRecord* data() { return static_cast<CountedRecord*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void CountedRecordArray::BSTArray_RemoveFast_4(uint32_t index, uint32_t count)
{
    uint32_t tail = base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    CountedRecord* records = data() + index;
    for (uint32_t i = 0; i < count; ++i)
        records[i].~CountedRecord();
    base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(CountedRecord));
    base.size -= count;
}
}   // namespace f4m_140748100

// @f4 0x1407481b0
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1407481c0 {
// BSTObjectArena_Reserve: hands out the next 8-byte slot from a chain of 32-slot blocks. When the current
// block is full (or there is none), takes a block from the free list or allocates a new one,
// appends it to the chain and continues from its start. Returns the slot.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotChain
{
    void** BSTObjectArena_Reserve();
    SlotBlock* BSTObjectArenaScrapAlloc_Allocate(uint64_t a_size);

    void* unk00;
    void* unk08;
    SlotBlock** tailLink;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** cursor;
    SlotBlock* first;
    uint32_t count;
};

void** SlotChain::BSTObjectArena_Reserve()
{
    if (!current || cursor == reinterpret_cast<void**>(&current->next)) {
        SlotBlock* block = freeBlocks;
        if (block) {
            freeBlocks = block->next;
        } else {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(SlotBlock));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!first) {
            first = block;
        }
    }
    void** slot = cursor;
    ++count;
    cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1407481c0

// @f4 0x140748240
// BSTArray<unsigned short,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140748250 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 2);
}
}   // namespace f4m_140748250

// @f4 0x140748280
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140748290 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140748290

// @f4 0x1407482c0
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1407482d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_1407482d0

// @f4 0x140748300
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140748310 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSNavmeshTriangleArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 24  /* sizeof(BSNavmeshTriangle) */);
}
}   // namespace f4m_140748310

// @f4 0x140748340
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140748350 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_4(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_4(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140748350

// @f4 0x140748380
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140748390 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_5(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_5(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_140748390

// @f4 0x1407483c0
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1407483d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_6(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_6(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 20);
}
}   // namespace f4m_1407483d0

// @f4 0x140748400
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140748410 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_7(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_7(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_140748410

// @f4 0x140748440
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140748450 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_8(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_8(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140748450

// @f4 0x140748480
// BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140748490 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_9(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_9(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140748490

// @f4 0x1407484f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:370
namespace f4m_140748500 {
struct SetEntry
{
    uint16_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_6(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140748500

// @f4 0x140748690
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocato   bstscattertable.h:370
namespace f4m_1407486a0 {
struct ScatterEntry_1407486a0 {
    uint16_t key;
    uint8_t valueBytes[0xe];
    ScatterEntry_1407486a0* next;
};

struct ScatterTable_1407486a0;
extern ScatterEntry_1407486a0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1407486a0* table, ScatterEntry_1407486a0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_1407486a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1407486a0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_1407486a0* entries, uint32_t hash, const ScatterEntry_1407486a0* entry);
};

bool ScatterTable_1407486a0::InsertEntry(ScatterEntry_1407486a0* entries, uint32_t hash, const ScatterEntry_1407486a0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_1407486a0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_1407486a0), entry, sizeof(ScatterEntry_1407486a0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_1407486a0* freeSlot = BSTScatterTableKernel_GetNewEntry_2(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            ScatterEntry_1407486a0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_1407486a0), entry, sizeof(ScatterEntry_1407486a0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_1407486a0), bucket, sizeof(ScatterEntry_1407486a0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_1407486a0), entry, sizeof(ScatterEntry_1407486a0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1407486a0

// @f4 0x1407487e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:370
namespace f4m_1407487f0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1407487f0

// @f4 0x140748930
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_140748940 {
// BSTScatterTableBase_SetAtImpl_4: inserts a key and its value into a scatter table keyed by 16-bit values, growing the table until the
// insertion succeeds.


void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint16_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 16-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_3(Entry* table, uint32_t hash, const uint16_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_3();  // grows the table
    void BSTScatterTableBase_SetAtImpl_4(const uint16_t& key, const TableValue& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_4(const uint16_t& key, const TableValue& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt_3(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_3();
}
}   // namespace f4m_140748940

// @f4 0x1407489c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<   bstscattertable.h:1077
namespace f4m_1407489d0 {
void BSCRC32_GenerateCRC(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable_140748940_1407489d0
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool BSTScatterTableKernel_SetAt_2(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void BSTScatterTableBase_Rehash_2();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, a_key, 0);
        return crc;
    }

    void BSTScatterTableBase_SetAtImpl_7(const unsigned short* a_key, void* a_value);
};

void HashTable_140748940_1407489d0::BSTScatterTableBase_SetAtImpl_7(const unsigned short* a_key, void* a_value)
{
    const unsigned int hash = HashKey(*a_key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(entries, hash, a_key, a_value, &existed)) {
        BSTScatterTableBase_Rehash_2();
    }
}
}   // namespace f4m_1407489d0

// @f4 0x140748a50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1077
namespace f4m_140748a60 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140748a60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140748a60* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140748a60* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_8(HashMap_140748a60* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140748a60

// @f4 0x140748b10
// BSTArray<unsigned short,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140748b20 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// The engine's dynamic array of 16-bit items, built on the shared allocator and base types.
class WordArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data)
            size = 0;
    }

    bool BSTArray_SetSize(uint32_t newSize);
};

// Sets the number of items, growing the block when needed; returns false when it cannot grow.
bool WordArray::BSTArray_SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0)
    {
        clear();
    }
    else if (newSize == size)
    {
        result = true;
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(uint16_t));
        else
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(uint16_t));
    }
    if (result)
        size = newSize;
    return result;
}
}   // namespace f4m_140748b20

// @f4 0x140748ba0
// BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140748bb0 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems(void*, uint32_t, uint32_t);
}

struct RefObj {
    virtual ~RefObj() = 0;
    volatile long refCount;
};
struct ArrElem {
    RefObj* ptr;
    uint8_t rest[0x8];
    __forceinline ~ArrElem() {
        RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x140748bb0
    bool BSTArray_SetSize_4(uint32_t newSize);
};

bool DynArray::BSTArray_SetSize_4(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_140748bb0

// @f4 0x140748ca0
// BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140748cb0 {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_2(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSNavmeshEdgeExtraInfoArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_2(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_2(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140748cb0

// @f4 0x140748d40
// BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140748d50 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshTriangleArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 24  /* sizeof(BSNavmeshTriangle) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 24  /* sizeof(BSNavmeshTriangle) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140748d50

// @f4 0x140748dd0
// BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140748de0 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems_4(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_3(void*, uint32_t, uint32_t);
}

struct RefObj {
    virtual ~RefObj() = 0;
    volatile long refCount;
};
struct ArrElem {
    RefObj* ptr;
    uint8_t rest[0x8];
    __forceinline ~ArrElem() {
        RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x140748de0
    bool BSTArray_SetSize_5(uint32_t newSize);
};

bool DynArray::BSTArray_SetSize_5(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_4(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_3(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_4(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_140748de0

// @f4 0x140748ed0
// BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140748ee0 {
struct BSNavmeshVertex;  // BSNavmeshVertex
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshVertexArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 12  /* sizeof(BSNavmeshVertex) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(BSNavmeshVertex) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140748ee0

// @f4 0x140748f60
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140748f70 {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshWaypointArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 20  /* sizeof(BSNavmeshWaypoint) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 20  /* sizeof(BSNavmeshWaypoint) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140748f70

// @f4 0x140748ff0
// BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140749000 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// BSTArray of 12-byte elements.
struct Element12Array : BSTArrayHeapAllocator, BSTArrayBase
{
    bool BSTArray_SetSize_6(uint32_t newSize);
};

// Sets the element count, growing the block first when needed; returns false when the allocation fails.
bool Element12Array::BSTArray_SetSize_6(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (newSize == size)
    {
        ok = true;  // already the right size
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, 12);
        else
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12);
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_140749000

// @f4 0x140749080
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140749090 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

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
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BSNavmeshObstacleUndoData : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x140749090
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<BSNavmeshObstacleUndoData> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_140749090

// @f4 0x1407491b0
// BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1407491c0 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1407491c0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_3(PointerArray_1407491c0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1407491c0

// @f4 0x1407494f0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140749500 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140749500

// @f4 0x142a64670
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a64680 {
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
}   // namespace f4m_142a64680

// @f4 0x142a646a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a646b0 {
// At-exit destructor of a global.
void BSPointerHandleManager_HandleManagerLock();
// atexit
int BSReadWriteLock_ctor(void (*function)());

// Static initializer: schedule the destructor of a global that needs no dynamic construction.
void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a646b0

// @f4 0x142a646b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a646c0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a646c0

// @f4 0x142a646c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a646d0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a646d0

// @f4 0x142a646d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a646e0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a646e0

// @f4 0x142a646e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a646f0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a646f0

// @f4 0x142a646f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a64700 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a64700

// @f4 0x142a64700
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a64710 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a64710

// @f4 0x142a64770
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a64780 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a64780

// @f4 0x142a64790
// `anonymous namespace'::`dynamic initializer for 'sNavMeshFactory''   navmesh.cpp:44
namespace f4m_142a647a0 {
extern unsigned char sNavMeshFactory_f[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sNavMeshFactory();

void init_sNavMeshFactory()
{
    IFormFactory_RegisterFormFactory(0x4c, sNavMeshFactory_f);
    atexit_f(destroy_sNavMeshFactory);
}
}   // namespace f4m_142a647a0

// @f4 0x142a647c0
// `anonymous namespace'::`dynamic initializer for 'uNavmeshTriangleCountInteriorWarnThreshold''   navmesh.cpp:90
namespace f4m_142a647d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143743f00;   // INISetting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uNavmeshTriangleCountInteriorWarnThreshold();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration": registers it with the INISettingCollection.
// src: STRING "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration" (the key of the setting at DAT_143743f00)
void InitINISetting_uNavmeshTriangleCountInteriorWarnThreshold_NavMeshGeneration()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143743f00);
    etMemContextS = uiSaved;
    atexit_f(destroy_uNavmeshTriangleCountInteriorWarnThreshold);
}
}   // namespace f4m_142a647d0

// @f4 0x142a64820
// `anonymous namespace'::`dynamic initializer for 'uNavmeshTriangleCountWarnThreshold''   navmesh.cpp:89
namespace f4m_142a64830 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143743ee8;   // INISetting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uNavmeshTriangleCountWarnThreshold();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration": registers it with the INISettingCollection.
// src: STRING "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration" (the key of the setting at DAT_143743ee8)
void InitINISetting_uNavmeshTriangleCountWarnThreshold_NavMeshGeneration()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143743ee8);
    etMemContextS = uiSaved;
    atexit_f(destroy_uNavmeshTriangleCountWarnThreshold);
}
}   // namespace f4m_142a64830

// @f4 0x142a64880
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a64890 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05f84;
extern float DAT_145a05f88;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05f84 = fBS2HkScaleSC_f;
    DAT_145a05f88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a64890

// @f4 0x142a648b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a648c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05f74;
extern float DAT_145a05f78;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05f74 = fHk2BSScaleSC;
    DAT_145a05f78 = fHk2BSScaleSC;
}
}   // namespace f4m_142a648c0

// @f4 0x142bbd7c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbd7d0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bbd7d0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbd7d0

// @f4 0x142bbd820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbd830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbd830

// @f4 0x142bbd830
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbd840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbd840

// @f4 0x142bbd840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbd850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbd850

// @f4 0x142bbd850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbd860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbd860

// @f4 0x142bbd860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbd870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbd870

// @f4 0x142bbd8e0
// `anonymous namespace'::`dynamic atexit destructor for 'uNavmeshTriangleCountInteriorWarnThreshold''
namespace f4m_142bbd8f0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration".
extern SettingT<INISettingCollection> DAT_143743f00;

// Exit-time destructor of the INI setting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration".  src: STRING "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration" (the setting's key)
void DestroyINISetting_uNavmeshTriangleCountInteriorWarnThreshold_NavMeshGeneration()
{
    DAT_143743f00.~SettingT();
}
}   // namespace f4m_142bbd8f0

// @f4 0x142bbd920
// `anonymous namespace'::`dynamic atexit destructor for 'uNavmeshTriangleCountWarnThreshold''
namespace f4m_142bbd930 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration".
extern SettingT<INISettingCollection> DAT_143743ee8;

// Exit-time destructor of the INI setting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration".  src: STRING "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration" (the setting's key)
void DestroyINISetting_uNavmeshTriangleCountWarnThreshold_NavMeshGeneration()
{
    DAT_143743ee8.~SettingT();
}
}   // namespace f4m_142bbd930
