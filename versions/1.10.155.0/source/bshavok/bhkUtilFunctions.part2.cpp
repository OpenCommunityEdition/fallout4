#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include <string.h>
#include <new>

// @f4 0x141d8bbc0
// bhkUtilFunctions::CreateUniquePhysicsSystem   bhkutilfunctions.cpp:451
namespace f4m_141d8bbd0 {
class NiAVObject;

class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;

    BSScrapArrayAllocator()
        : pScrapHeap(0)
        , pData(0)
        , uiCapacity(0)
    {
    }

    void Deallocate();
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);

template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    explicit BSScrapArray(uint32_t initialCapacity)
        : allocator()
    {
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, initialCapacity, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (allocator.pData) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

class bhkPhysicsSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual bhkPhysicsSystem* CreateUniqueCopy(BSScrapArray<uint32_t>& bodyIndices);
};

class bhkNPCollisionObject {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    bhkPhysicsSystem* pPhysicsSystem;
};

struct FindFirstCollisionVisitor {
    bhkNPCollisionObject** ppFound;
    explicit FindFirstCollisionVisitor(bhkNPCollisionObject** p) : ppFound(p) {}
};

struct CollectBodiesVisitor {
    BSScrapArray<uint32_t>* pBodyIndices;
    explicit CollectBodiesVisitor(BSScrapArray<uint32_t>* p) : pBodyIndices(p) {}
};

struct AssignBodiesVisitor {
    uint32_t* pCurrentBodyIdx;
    bhkPhysicsSystem* pUniqueSystem;
    AssignBodiesVisitor(uint32_t* idx, bhkPhysicsSystem* sys)
        : pCurrentBodyIdx(idx)
        , pUniqueSystem(sys)
    {
    }
};

void BSVisit_TraverseScenegraphNPCollision(NiAVObject& ar3d, const FindFirstCollisionVisitor& visitor);
void BSVisit_TraverseScenegraphNPCollision_2(NiAVObject& ar3d, const CollectBodiesVisitor& visitor);
void BSVisit_TraverseScenegraphNPCollision_3(NiAVObject& ar3d, const AssignBodiesVisitor& visitor);

inline bhkNPCollisionObject* FindFirstCollision(NiAVObject& ar3d)
{
    bhkNPCollisionObject* pFound = 0;
    BSVisit_TraverseScenegraphNPCollision(ar3d, FindFirstCollisionVisitor(&pFound));
    return pFound;
}

namespace bhkUtilFunctions {

// src: PC_PDB_2019 0x141d8bbd0
bool CreateUniquePhysicsSystem(NiAVObject& ar3d)
{
    bhkNPCollisionObject* pFound = FindFirstCollision(ar3d);

    if (pFound && pFound->pPhysicsSystem) {
        bhkPhysicsSystem* pSystem = pFound->pPhysicsSystem;
        BSScrapArray<uint32_t> bodyIdxA(32);
        BSVisit_TraverseScenegraphNPCollision_2(ar3d, CollectBodiesVisitor(&bodyIdxA));

        if (bodyIdxA.base.size != 0) {
            bhkPhysicsSystem* pUniqueSystem = pSystem->CreateUniqueCopy(bodyIdxA);
            if (pUniqueSystem) {
                uint32_t uicurrentBodyIdx = 0;
                BSVisit_TraverseScenegraphNPCollision_3(ar3d, AssignBodiesVisitor(&uicurrentBodyIdx, pUniqueSystem));
            }
        }
    }
    return false;
}

} // namespace bhkUtilFunctions
}   // namespace f4m_141d8bbd0

// @f4 0x141d8c610
// bhkUtilFunctions::UpdateBodyVelocities   bhkutilfunctions.cpp:1322
namespace f4m_141d8c620 {
// A 3x3 rotation stored as three rows of four floats.  src: modding community (NiMatrix3)
class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            float w = other.entry[i][3];
            float z = other.entry[i][2];
            float y = other.entry[i][1];
            float x = other.entry[i][0];
            entry[i][0] = x;
            entry[i][1] = y;
            entry[i][2] = z;
            entry[i][3] = w;
        }
        return *this;
    }

    float entry[3][4];
};

// Rotation, translation and scale.  src: modding community (NiTransform)
class NiTransform {
public:
    NiTransform() : scale(1.0f) {}
    NiTransform& operator=(const NiTransform& other)
    {
        rotate = other.rotate;
        translate.x = other.translate.x;
        translate.y = other.translate.y;
        translate.z = other.translate.z;
        scale = other.scale;
        return *this;
    }

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

void NiTransform_MakeIdentity(NiTransform* transform);

// The scene object; its world transform sits at 0x70.  src: modding community (NiAVObject::world)
class Unknown141d8c620Node {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    NiTransform world;
};

class Unknown141d8c620 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Unknown141d8c620Node* node;
};

class Unknown141d8c620Data;
void hknpBSWorld_unmarkForRead(Unknown141d8c620Data* data);
void hknpBSWorld_unmarkForWrite(Unknown141d8c620Data* data);

// Owns a data block until it is released; the state picks how it is released (2: nothing held).
class Unknown141d8c620Holder {
public:
    Unknown141d8c620Holder(Unknown141d8c620Holder* other) : data(nullptr), state(2)
    {
        if (other && other->data) {
            data = other->data;
            state = other->state;
            other->data = nullptr;
            other->state = 2;
        }
    }
    ~Unknown141d8c620Holder()
    {
        if (data) {
            if (state == 0) {
                hknpBSWorld_unmarkForRead(data);
            } else {
                hknpBSWorld_unmarkForWrite(data);
            }
        }
    }

    Unknown141d8c620Data* data;
    int state;
};

void TraverseScenegraphUpdateBodyVelocities_f(Unknown141d8c620* object, NiTransform* transform, Unknown141d8c620Holder* holder);

// Hands the object, its node's world transform (identity without a node) and the held data on.
void bhkUtilFunctions_UpdateBodyVelocities(Unknown141d8c620* object, Unknown141d8c620Holder* source)
{
    Unknown141d8c620Holder holder(source);
    NiTransform transform;
    if (object && object->node) {
        transform = object->node->world;
    } else {
        NiTransform_MakeIdentity(&transform);
    }
    TraverseScenegraphUpdateBodyVelocities_f(object, &transform, &holder);
}
}   // namespace f4m_141d8c620

// @f4 0x141d8c7b0
// bhkUtilFunctions::CanAddToCombinedShape   bhkutilfunctions.cpp:1633
#pragma push_macro("g_vectorfConstants")
namespace f4m_141d8c7c0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpShapeCollector;

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() { m_key = 0xffffffff; m_size = 0; }
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeKeyIteratorState {
    hknpShapeKeyIteratorState() : m_path(), m_node(0), m_index(0) {}
    hknpShapeKeyPath m_path;
    const void* m_node;
    int m_index;
};

template <class T>
class hkRelArray {
public:
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual int getNextShapeKeys(hknpShapeKey* keysOut, int maxKeys, hknpShapeKey previousKey, hknpShapeKeyIteratorState* state) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector) const;

    hkUint16 m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    void* m_properties;
};

class hknpConvexShape : public hknpShape {
public:
    virtual int calcSize() const;
};

class hknpScaledConvexShapeBase : public hknpShape {
public:
    char m_padding[8];
    const hknpConvexShape* m_childShape;
};

struct hknpShapeInstance {
    bool isEmpty() const { return m_padding[4] != 0; }
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[30];
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpCompoundShape : public hknpShape {
public:
    int getCapacity() const { return m_instances.getSize(); }
    bool isAllocated(hknpShapeInstanceId id) const { return !m_instances[id.value()].isEmpty(); }
    __forceinline void getAllInstanceIds(hkArray<hknpShapeInstanceId>& instanceIdsOut) const {
        const int capacity = getCapacity();
        instanceIdsOut.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            if (isAllocated(hknpShapeInstanceId(i))) {
                instanceIdsOut.pushBackUnchecked(hknpShapeInstanceId(i));
            }
        }
    }
    const hknpShape* getInstanceShape(hknpShapeInstanceId id) const { return m_instances[id.value()].m_shape; }
    hkUint32 m_shapeTagCodecInfo;
    hkAabb m_aabb;
    hkVector4f m_boundingSphere;
    hkArray<hknpShapeInstance> m_instances;
};

class hknpTriangleShape : public hknpShape {
public:
    hkVector4f* getVertices() { return m_vertices.begin(); }
    hkVector4f* getPlanes() { return m_planes.begin(); }

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d) {
        hkVector4f* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f normal;
        hkVector4Util::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        hkVector4f plane;
        plane.setXYZ_W(normal, -a.dot<3>(normal));
        plane.mul(invLength);
        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = d;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(3);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    char m_convexData[8];
    hkRelArray<hkVector4f> m_vertices;
    char m_polytopeData[0xc];
    hkRelArray<hkVector4f> m_planes;
};


class hknpInplaceTriangleShape {
public:
    hknpInplaceTriangleShape(hkReal radius);
    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeCollector {
    enum { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    hknpShapeCollector(hknpTriangleShape* prototype) : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf& transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_shapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags = SCALE_IDENTITY;
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= IS_IDENTITY;
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags & TRIANGLES) {
            hknpTriangleShape* triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1], m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags = triangleFlags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(triangleFlags & 0x1000)) {
                hkVector4f* vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
        }
        m_shapeTagOut = m_shapeTags[index];
    }

    __forceinline const hknpShape* getShape(int index) {
        if (!m_shapeOut) {
            prepareShape(index);
        }
        return m_shapeOut;
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape*>(&m_inplaceTriangle)), m_inplaceTriangle(0.01f) {}
    char m_leafData[0xc50 - 0x440];
    hknpInplaceTriangleShape m_inplaceTriangle;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray() {
        if (!wasReallocated()) {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};


namespace bhkUtilFunctions {
bool CanAddToCombinedShape(const hknpShape* apShape);
}

// src: PC_PDB_2019 0x141d8c7c0
bool bhkUtilFunctions::CanAddToCombinedShape(const hknpShape* apShape)
{
    bool bResult = true;
    if (apShape) {
        switch (apShape->getType()) {
        case 5: {
            hknpShapeKey shapeKey = 0xffffffff;
            for (int more = apShape->getNextShapeKeys(&shapeKey, 1, 0xffffffff, &hknpShapeKeyIteratorState());
                 more && shapeKey != 0xffffffff && bResult;
                 more = apShape->getNextShapeKeys(&shapeKey, 1, shapeKey, &hknpShapeKeyIteratorState())) {
                hknpShapeCollectorWithInplaceTriangle collector;
                collector.reset(hkTransformf::getIdentity(), 10);
                apShape->getLeafShapes(&shapeKey, 1, &collector);
                bResult = CanAddToCombinedShape(collector.getShape(0));
            }
            break;
        }
        case 7:
        case 8: {
            hkLocalArray<hknpShapeInstanceId> instanceIds(16);
            const hknpCompoundShape* compound = static_cast<const hknpCompoundShape*>(apShape);
            compound->getAllInstanceIds(instanceIds);
            for (int i = 0; i < instanceIds.getSize() && bResult; ++i) {
                bResult = CanAddToCombinedShape(compound->getInstanceShape(instanceIds[i]));
            }
            break;
        }
        case 11:
            bResult = CanAddToCombinedShape(static_cast<const hknpScaledConvexShapeBase*>(apShape)->m_childShape);
            break;
        case 0:
        case 2:
        case 3:
        case 4:
            bResult = apShape->calcSize() <= 0x800;
            break;
        case 1:
            bResult = static_cast<const hknpConvexShape*>(apShape)->hknpConvexShape::calcSize() <= 0x800;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_141d8c7c0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d8dc90
// bhkUtilFunctions::AttachCollisionObjects   bhkutilfunctions.cpp:1164
namespace f4m_141d8dca0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct BSTObjectArenaScrapAllocBase {
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(const iterator &it) : cur(it.cur), page(it.page) {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->entries + N) {
        page = page->next;
        if (page)
          cur = page->entries;
      }
    }
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freePages(0), write(0), read(0),
        count(0) {}
  ~BSTObjectArena();
  T *EndCursor() {
    T *e = write;
    if (tail && e >= tail->entries + N) {
      Page *n = tail->next;
      if (n)
        e = n->entries;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return read == write ? iterator(EndCursor(), 0)
                         : iterator(head ? read : 0, head);
  }
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
class hkpConstraintData : public hkReferencedObject {
public:
  virtual int getType() const;
};
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  hknpConstraintId m_id;
  unsigned short m_immediateId;
  unsigned char m_flags, m_type;
  void *m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  void *m_runtime;
  hkUlong m_userData;
};

class hknpConstraintManager {
public:
  class Iterator {
  public:
    hknpConstraint *buffer;
    unsigned endIndex;
    hknpConstraintId id;
    Iterator(const hknpConstraintManager &) throw();
    const hknpConstraint &getConstraint() const { return buffer[id.value()]; }
    void next() {
      while (++id.m_value < endIndex)
        if (buffer[id.value()].m_bodyIdA.value() != 0x7fffffff)
          return;
      id.m_value = 0x7fffffff;
    }
  };
};
class hknpBSWorld {
public:
  struct Body {
    char properties[0x68];
    unsigned motionId;
    char dynamics[0x24];
  };
  hknpConstraintManager::Iterator getConstraintIterator() {
    hknpThreadSafetyCheck::Accessor<0> guard(m_threadSafetyCheck);
    return hknpConstraintManager::Iterator(m_constraintManager);
  }
  const Body &getBody(hknpBodyId id) {
    hknpThreadSafetyCheck::Accessor<0> guard(m_threadSafetyCheck);
    return bodies[(int)id.value()];
  }
  char worldHeader[0x20];
  Body *bodies;
  char bodyAndMotionManagers[0xf8];
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x121];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};
class NiAVObject;
class bhkNPCollisionObject {
public:
  hknpBodyId GetBodyId() const throw();
};
typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
    CollisionArena;
struct CollectObjects {
  CollisionArena *arena;
  explicit CollectObjects(CollisionArena *a) : arena(a) {}
};
extern void BSVisit_TraverseScenegraphNPCollision_4(NiAVObject *, const CollectObjects &) throw();
extern hknpBSWorld *bhkNPCollisionObject_AccessWorld(const bhkNPCollisionObject *) throw();
extern bool bhkNPCollisionObject_IsAddedToWorld(const bhkNPCollisionObject *) throw();
extern void hknpWorld_disableConstraint(hknpBSWorld *, unsigned) throw();
extern void hknpBSWorld_attachBodies(hknpBSWorld *, hknpBodyId, const hknpBodyId *, int, int) throw();
extern float bhkNPCollisionObject_GetMass(const bhkNPCollisionObject *) throw();
extern void hknpWorld_rebuildMotionMassProperties(hknpBSWorld *, unsigned, int) throw();
extern void hknpBSWorld_setBodyMass(hknpBSWorld *, hknpBodyId, float) throw();
namespace bhkUtilFunctions {
namespace AttachCollisionObjectsMassMode {
enum Enum { RebuildMass, CombinedMass, KeepMass };
}
// src: PC_PDB_2019 0x141d8dca0
void AttachCollisionObjects(
    NiAVObject *apObject,
    AttachCollisionObjectsMassMode::Enum aeAttachCollisionObjectsMassMode) {
  CollisionArena collisionObjectsA;
  BSVisit_TraverseScenegraphNPCollision_4(apObject, CollectObjects(&collisionObjectsA));
  if (collisionObjectsA.count > 1) {
    hknpBSWorld *world = bhkNPCollisionObject_AccessWorld(*collisionObjectsA.begin());
    float totalMass = 0.0f;
    hkLocalArray<hknpBodyId> bodiesToAttach(collisionObjectsA.count);
    for (auto object = collisionObjectsA.begin(), end = collisionObjectsA.end();
         object != end; ++object)
      if (bhkNPCollisionObject_IsAddedToWorld(*object)) {
        bodiesToAttach.pushBack((*object)->GetBodyId());
        totalMass += bhkNPCollisionObject_GetMass(*object);
      }
    if (bodiesToAttach.getSize() > 1) {
      hknpConstraintManager::Iterator it = world->getConstraintIterator();
      for (; it.id.value() != 0x7fffffff; it.next()) {
        if (bodiesToAttach.indexOf(it.getConstraint().m_bodyIdA) != -1 &&
            bodiesToAttach.indexOf(it.getConstraint().m_bodyIdB) != -1)
          hknpWorld_disableConstraint(world, it.id.value());
      }
      hknpBSWorld_attachBodies(world, bodiesToAttach[0], bodiesToAttach.begin() + 1,
                    bodiesToAttach.getSize() - 1, 2);
      if (aeAttachCollisionObjectsMassMode != AttachCollisionObjectsMassMode::KeepMass) {
        const hknpBSWorld::Body &body = world->getBody(bodiesToAttach[0]);
        hknpWorld_rebuildMotionMassProperties(world, body.motionId, 0);
        if (aeAttachCollisionObjectsMassMode == AttachCollisionObjectsMassMode::CombinedMass)
          hknpBSWorld_setBodyMass(world, bodiesToAttach[0], totalMass);
      }
    }
  }
}
}
}   // namespace f4m_141d8dca0

// @f4 0x141d8e150
// bhkUtilFunctions::DetachCollisionObjects   bhkutilfunctions.cpp:1219
namespace f4m_141d8e160 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct BSTObjectArenaScrapAllocBase {
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(const iterator &it) : cur(it.cur), page(it.page) {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->entries + N) {
        page = page->next;
        if (page)
          cur = page->entries;
      }
    }
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freePages(0), write(0), read(0),
        count(0) {}
  ~BSTObjectArena();
  T *EndCursor() {
    T *e = write;
    if (tail && e >= tail->entries + N) {
      Page *n = tail->next;
      if (n)
        e = n->entries;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return read == write ? iterator(EndCursor(), 0)
                         : iterator(head ? read : 0, head);
  }
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
class hkpConstraintData : public hkReferencedObject {
public:
  virtual int getType() const;
};
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  hknpConstraintId m_id;
  unsigned short m_immediateId;
  unsigned char m_flags, m_type;
  void *m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  void *m_runtime;
  hkUlong m_userData;
};

class hknpConstraintManager {
public:
  class Iterator {
  public:
    hknpConstraint *buffer;
    unsigned endIndex;
    hknpConstraintId id;
    Iterator(const hknpConstraintManager &) throw();
    const hknpConstraint &getConstraint() const { return buffer[id.value()]; }
    void next() {
      while (++id.m_value < endIndex)
        if (buffer[id.value()].m_bodyIdA.value() != 0x7fffffff)
          return;
      id.m_value = 0x7fffffff;
    }
  };
};
class hknpBSWorld {
public:
  char bodyAndMotionManagers[0x120];
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x121];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};
class NiAVObject;
class bhkNPCollisionObject {
public:
  hknpBodyId GetBodyId() const throw();
};
typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
    CollisionArena;
struct CollectObjects {
  CollisionArena *arena;
  explicit CollectObjects(CollisionArena *a) : arena(a) {}
};
extern void BSVisit_TraverseScenegraphNPCollision_4(NiAVObject *, const CollectObjects &) throw();
extern hknpBSWorld *bhkNPCollisionObject_AccessWorld(const bhkNPCollisionObject *) throw();
extern bool bhkNPCollisionObject_IsAddedToWorld(const bhkNPCollisionObject *) throw();
extern void hknpWorld_enableConstraint(hknpBSWorld *, unsigned, int) throw();
extern void hknpBSWorld_detachBodies(hknpBSWorld *, const hknpBodyId *, int, int) throw();
extern bhkNPCollisionObject *bhkNPCollisionObject_Getbhk(const hknpBSWorld *,
                                           const hknpBodyId &) throw();
extern float bhkNPCollisionObject_GetMassFromSystemData(const bhkNPCollisionObject *) throw();
extern bool bhkNPCollisionObject_SetMass(bhkNPCollisionObject *, float) throw();
namespace bhkUtilFunctions {
namespace DetachCollisionObjectsMassMode {
enum Enum { RestoreMass };
}
// src: PC_PDB_2019 0x141d8e160
void DetachCollisionObjects(
    NiAVObject *apObject,
    DetachCollisionObjectsMassMode::Enum aeDetachCollisionObjectsMassMode) {
  CollisionArena collisionObjectsA;
  BSVisit_TraverseScenegraphNPCollision_4(apObject, CollectObjects(&collisionObjectsA));
  if (collisionObjectsA.count > 1) {
    hknpBSWorld *world = bhkNPCollisionObject_AccessWorld(*collisionObjectsA.begin());
    hkLocalArray<hknpBodyId> bodiesToDetach(collisionObjectsA.count);
    for (auto object = collisionObjectsA.begin(), end = collisionObjectsA.end();
         object != end; ++object)
      if (bhkNPCollisionObject_IsAddedToWorld(*object))
        bodiesToDetach.pushBack((*object)->GetBodyId());
    if (bodiesToDetach.getSize() > 1) {
      world->m_threadSafetyCheck.acquireReadAccess();
      hknpConstraintManager::Iterator it(world->m_constraintManager);
      world->m_threadSafetyCheck.releaseReadAccess();
      for (; it.id.value() != 0x7fffffff; it.next()) {
        if (bodiesToDetach.indexOf(it.getConstraint().m_bodyIdA) != -1 &&
            bodiesToDetach.indexOf(it.getConstraint().m_bodyIdB) != -1)
          hknpWorld_enableConstraint(world, it.id.value(), 1);
      }
      hknpBSWorld_detachBodies(world, bodiesToDetach.begin(), bodiesToDetach.getSize(), 0);
      if (aeDetachCollisionObjectsMassMode ==
          DetachCollisionObjectsMassMode::RestoreMass) {
        for (auto body = bodiesToDetach.begin(), end = bodiesToDetach.end();
             body != end; ++body) {
          bhkNPCollisionObject *object = bhkNPCollisionObject_Getbhk(world, *body);
          if (object)
            bhkNPCollisionObject_SetMass(object, bhkNPCollisionObject_GetMassFromSystemData(object));
        }
      }
    }
  }
}
} // namespace bhkUtilFunctions
}   // namespace f4m_141d8e160

// @f4 0x141d8ead0
// bhkUtilFunctions::GatherAttachedAndConstrainedSystemBodies   bhkutilfunctions.cpp:1028
namespace f4m_141d8eae0 {
class hknpBSWorld;

struct hknpBodyId {
  hkUint32 m_value;
  bool operator==(const hknpBodyId &other) const { return m_value == other.m_value; }
  bool operator<=(const hknpBodyId &other) const { return m_value <= other.m_value; }
};

class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase();
  void *pArena;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned int auiSize) const;
};

template <class Key> class BSTScrapSet {
public:
  struct Entry {
    Key key;
  };
};

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

template <>
class BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    : public BSTObjectArenaScrapAlloc {
public:
  typedef BSTScrapSet<hknpBodyId>::Entry Entry;
  enum { Capacity = 8 };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned int size;
  };

  BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(Capacity), pRoot(0), pAvailNodes(0) {
    Node *root = static_cast<Node *>(Allocate(128));
    root->size = 0;
    root->children[0] = 0;
    pRoot = root;
  }
  ~BSTBTreePolicy();

  bool SetAtImpl(const hknpBodyId &arKey, const hknpBodyId &arValue);

  bool HasKey(const hknpBodyId &arKey) const {
    if (!pRoot)
      return false;
    Node *node = pRoot;
    do {
      const unsigned int size = node->size;
      unsigned int lo = 0, hi = size;
      while (lo < hi) {
        const unsigned int mid = (lo + hi) >> 1;
        if (arKey <= node->keys[mid].key)
          hi = mid;
        else
          lo = mid + 1;
      }
      if (hi < size && node->keys[hi].key == arKey)
        return true;
      node = node->children[hi];
    } while (node);
    return false;
  }

  unsigned int uiActiveEntry;
  unsigned int uiAllocatedSize;
  Node *pRoot;
  Node *pAvailNodes;
};

extern void GatherConnectedBodies(const hknpBSWorld &arWorld, hknpBodyId aBodyId,
                          hkArray<hknpBodyId, hkContainerHeapAllocator> &arAttachedAndConstrainedBodies);

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8eae0
void GatherAttachedAndConstrainedSystemBodies(const hknpBSWorld &arWorld, hknpBodyId aBodyId,
                                              hkArray<hknpBodyId, hkContainerHeapAllocator> &arAttachedAndConstrainedBodies) {
  GatherConnectedBodies(arWorld, aBodyId, arAttachedAndConstrainedBodies);
  BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, false> processedBodies;
  processedBodies.SetAtImpl(aBodyId, aBodyId);
  bool bAdded;
  do {
    bAdded = false;
    for (int i = 0; i < arAttachedAndConstrainedBodies.getSize() && !bAdded; ++i) {
      if (!processedBodies.HasKey(arAttachedAndConstrainedBodies[i])) {
        GatherConnectedBodies(arWorld, arAttachedAndConstrainedBodies[i], arAttachedAndConstrainedBodies);
        processedBodies.SetAtImpl(arAttachedAndConstrainedBodies[i], arAttachedAndConstrainedBodies[i]);
        bAdded = true;
      }
    }
  } while (bAdded);
  const int index = arAttachedAndConstrainedBodies.indexOf(aBodyId);
  if (index != -1)
    arAttachedAndConstrainedBodies.removeAt(index);
}
}
}   // namespace f4m_141d8eae0

// @f4 0x141d8ec90
// bhkUtilFunctions::ScaleShape   bhkutilfunctions.cpp:1713
namespace f4m_141d8eca0 {
template <class T>
struct hkLocalArray : hkArray<T> {
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->begin())
            this->clear();
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    __forceinline void appendInstance(const T& instance)
    {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator().get(this), this, sizeof(T));
        ::new (reinterpret_cast<hkPlacementNewArg*>(this->m_data + this->m_size))
            T(instance.m_transform, instance.m_scale, instance.m_shape,
              instance.m_idA, instance.m_idB, instance.m_padding);
        ++this->m_size;
    }

    T* m_localMemory;
    int m_initialCapacity;
};

extern __declspec(align(16)) const float DAT_142e3ed00[4];

static inline float GetScaleComponent(const hkVector4f& scale)
{
    __m128 selected = _mm_and_ps(_mm_load_ps(DAT_142e3ed00), scale.m_quad);
    selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0x4e), selected);
    selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0xb1), selected);
    return _mm_cvtss_f32(selected);
}

class hknpShape;
class hknpConvexShape;
struct hknpShapeInstance;

void hknpShapeInstance_setShape(hknpShapeInstance* self, const hknpShape* shape);  // hknpShapeInstance::setShape
void hknpShapeInstance_setTransform(hknpShapeInstance* self, const hkTransformf& transform);  // hknpShapeInstance::setTransform
// The scale mode is passed as a 32-bit zero for every instance.
void hknpShapeInstance_setScale(hknpShapeInstance* self, const hkVector4f& scale, int mode);  // hknpShapeInstance::setScale
void* hkString_memSet(void* dst, int value, int n);  // fill

class hknpShape : public hkReferencedObject {
public:
    struct MassConfig;
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb() const;
    virtual const void* getMutationSignals() const;

    inline const hknpConvexShape* asConvexShape() const { return (m_flags & 1) ? reinterpret_cast<const hknpConvexShape*>(this) : 0; }
    inline const hknpConvexShape* asConvexPolytopeShape() const { return (m_flags & 2) ? reinterpret_cast<const hknpConvexShape*>(this) : 0; }

    unsigned short m_flags;
    float m_convexRadius;
    unsigned char m_pad[0x18];
};

class hknpConvexShape : public hknpShape {
public:
    struct Vertices {
        unsigned short m_size;
        unsigned short m_offset;
        const hkVector4f* begin() const
        {
            return reinterpret_cast<const hkVector4f*>(reinterpret_cast<hkUlong>(this) + m_offset);
        }
    } m_vertices;
};

class hknpSphereShape : public hknpConvexShape {};

class hknpMaskedShape : public hknpShape {
public:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShape : public hknpShape {
public:
    const hknpShape* m_childShape;
    hkVector4f m_scale;
};

extern const hkTransformf DAT_143828620;
extern const hkVector4f DAT_143828480;

struct hknpShapeInstance {
    __forceinline hknpShapeInstance() : m_shape(0), m_idA(0xffff), m_idB(0xffff)
    {
        m_transform = DAT_143828620;
        m_transform.getColumn(0).m_quad.m128_u32[3] = 0x3f000040;
        m_scale = DAT_143828480;
        hkString_memSet(&m_padding, 0, sizeof(m_padding));
    }

    hknpShapeInstance(const hknpShapeInstance& other);

    struct InstanceData {
        unsigned char m_prefix[4];
        unsigned char m_isFree;
        unsigned char m_tail[25];
    };
    __forceinline hknpShapeInstance(const hkTransformf& transform, const hkVector4f& scale,
                                  const hkRefPtr<hknpShape>& shape, const unsigned short& idA,
                                  const unsigned short& idB, const InstanceData& padding)
        : m_transform(transform), m_scale(scale), m_shape(shape), m_idA(idA), m_idB(idB), m_padding(padding)
    {
    }

    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<hknpShape> m_shape;
    unsigned short m_idA;
    unsigned short m_idB;
    InstanceData m_padding;
};

class hknpCompoundShape : public hknpShape {
public:
    unsigned char m_pad2[0x30];
    hkArray<hknpShapeInstance> m_elements;
};

struct hknpCompoundShapeCinfo {
    unsigned char m_prefix[0x10];
    bool m_hasMutationSignals;
    unsigned char m_tail[0x1f];
};

// The allocation address goes in first. The shape constructor calls supply the return pointer directly.
hknpShape* hknpScaledConvexShape_ctor(void* self, const hknpConvexShape* shape, const hkVector4f& scale, int mode);  // hknpScaledConvexShape
hknpShape* hknpMaskedShape_ctor(void* self, const hknpShape* shape);  // hknpMaskedShape
void hknpCompoundShapeCinfo_ctor(hknpCompoundShapeCinfo* self, const hknpShapeInstance* instances, int num, const hknpShape::MassConfig* massConfig);  // hknpCompoundShapeCinfo
hknpShape* hknpStaticCompoundShape_ctor(void* self, const hknpCompoundShapeCinfo& cinfo);  // hknpStaticCompoundShape
hknpShape* hknpDynamicCompoundShape_ctor(void* self, const hknpCompoundShapeCinfo& cinfo);  // hknpDynamicCompoundShape
hknpSphereShape* hknpSphereShape_createSphereShape(const hkVector4f& center, float radius);  // createSphereShape

static inline void* HeapAlloc(int numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(numBytes); }

struct InstanceIterator {
    InstanceIterator(const hknpCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
    void next()
    {
        const int max = m_shape.m_elements.getSize();
        while (++m_index < max) {
            if (m_shape.m_elements[(short)m_index].m_padding.m_isFree == 0)
                return;
        }
        m_index = -1;
    }
    bool isValid() const { return m_index != -1; }
    const hknpShapeInstance& getValue() const { return m_shape.m_elements[(short)m_index]; }

    const hknpCompoundShape& m_shape;
    int m_index;
};

namespace bhkUtilFunctions {
hknpShape* ScaleShape(const hknpShape& arOldShape, const hkVector4f& aScale);
}

// src: PC_PDB_2019 0x141d8eca0
hknpShape* bhkUtilFunctions::ScaleShape(const hknpShape& arOldShape, const hkVector4f& aScale)
{
    int type = arOldShape.getType();
    hknpShape* newShape = 0;
    if (type == 11) {
        const hknpScaledConvexShape& scaled = static_cast<const hknpScaledConvexShape&>(arOldShape);
        hkVector4f newScale;
        newScale.setMul(scaled.m_scale, aScale);
        void* mem = HeapAlloc(0x70);
        newShape = mem ? hknpScaledConvexShape_ctor(mem, scaled.m_childShape->asConvexShape(), newScale, 0) : 0;
    } else if (arOldShape.m_flags & 1) {
        if (type == 2) {
            const hknpConvexShape& convex = static_cast<const hknpConvexShape&>(arOldShape);
            const hkVector4f* vertices = convex.m_vertices.begin();
            float radius = GetScaleComponent(aScale) * convex.m_convexRadius;
            newShape = hknpSphereShape_createSphereShape(*vertices, radius);
        } else {
            void* mem = HeapAlloc(0x70);
            newShape = mem ? hknpScaledConvexShape_ctor(mem, arOldShape.asConvexShape(), aScale, 0) : 0;
        }
    } else if (arOldShape.m_flags & 2) {
        void* mem = HeapAlloc(0x70);
        newShape = mem ? hknpScaledConvexShape_ctor(mem, arOldShape.asConvexPolytopeShape(), aScale, 0) : 0;
    } else if (type == 12) {
        const hknpMaskedShape& masked = static_cast<const hknpMaskedShape&>(arOldShape);
        newShape = ScaleShape(*masked.m_childShape, aScale);
        void* mem = HeapAlloc(0x70);
        newShape = mem ? hknpMaskedShape_ctor(mem, newShape) : 0;
    } else if (type == 5) {
        hknpShapeInstance instance;
        hknpShapeInstance_setShape(&instance, &arOldShape);
        hknpShapeInstance_setTransform(&instance, DAT_143828620);
        hknpShapeInstance_setScale(&instance, aScale, 0);
        hknpCompoundShapeCinfo csCinfo;
        hknpCompoundShapeCinfo_ctor(&csCinfo, &instance, 1, 0);
        void* mem = HeapAlloc(0xd0);
        newShape = mem ? hknpStaticCompoundShape_ctor(mem, csCinfo) : 0;
    } else if (type == 7 || type == 8) {
        bool isDynamic = type == 8;
        hkLocalArray<hknpShapeInstance> scaledInstanceA(10);
        const hknpCompoundShape& compound = static_cast<const hknpCompoundShape&>(arOldShape);
        for (InstanceIterator it(compound); it.isValid(); it.next()) {
            const hknpShapeInstance& instance = it.getValue();
            hknpShapeInstance scaledInst(instance);
            const hkMxVectorf<1> origin(scaledInst.m_transform.getTranslation());
            hkVector4f factors;
            factors.setMul(instance.m_scale, aScale);
            const hkMxVectorf<1> newScale(factors);
            hkTransformf scaledTransf = scaledInst.m_transform;
            hkMxVectorf<1> translation;
            translation.setMul(newScale, origin);
            scaledTransf.setTranslation(translation.getVector<0>());
            hknpShapeInstance_setTransform(&scaledInst, scaledTransf);
            hknpShapeInstance_setScale(&scaledInst, newScale.getVector<0>(), 0);
            scaledInstanceA.appendInstance(scaledInst);
        }
        hknpCompoundShapeCinfo csCinfo;
        hknpCompoundShapeCinfo_ctor(&csCinfo, scaledInstanceA.begin(), scaledInstanceA.getSize(), 0);
        csCinfo.m_hasMutationSignals = arOldShape.getMutationSignals() != 0;
        void* mem = HeapAlloc(0xd0);
        if (isDynamic) {
            newShape = mem ? hknpDynamicCompoundShape_ctor(mem, csCinfo) : 0;
        } else {
            newShape = mem ? hknpStaticCompoundShape_ctor(mem, csCinfo) : 0;
        }
    }
    return newShape;
}
}   // namespace f4m_141d8eca0

// @f4 0x141d90250
// `anonymous namespace'::GatherConstrainedSystemBodiesHelper   bhkutilfunctions.cpp:936
namespace f4m_141d90260 {
class hknpBSWorld;
class bhkPhysicsSystem;
struct hknpConstraintCinfo;

// src: PDB 1.10.155 (struct BSContainer and its ForEachResult enumerators)
struct BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
};

// src: PDB 1.10.155 (struct hknpBodyId, its base hkHandle and the discriminant type)
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class hkpConstraintData, from the member type of hknpConstraintCinfo)
class hkpConstraintData;

// src: PDB 1.10.155 (struct hknpConstraintCinfo, its members at their offsets and the size)
struct hknpConstraintCinfo
{
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned char unknown010[8];
};

// src: PDB 1.10.155 (class bhkPhysicsSystem and the size; the two constraint accessors have no shared-map name)
class bhkPhysicsSystem
{
public:
    unsigned int bhkPhysicsSystem_GetNumConstraintCinfo() const; // bhkPhysicsSystem::GetNumConstraintCinfo
    const hknpConstraintCinfo& bhkPhysicsSystem_GetConstraintCinfo(unsigned int auiConstraintIdx) const; // bhkPhysicsSystem::GetConstraintCinfo

    unsigned char unknown000[0x28];
};

// src: PDB 1.10.155 (class NiPointer over its object pointer)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class bhkNPCollisionObject, spSystem, uiSystemBodyIdx, the size and Getbhk)
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

    unsigned int QSystemBodyIdx() const { return uiSystemBodyIdx; }

    unsigned char unknown000[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAllocBase, pScrapHeap and the size)
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAlloc, its base and Allocate)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class TMapKey, class TMapValue, class TEntry, class TAllocator, unsigned int NodeSizeParam, unsigned int NodeOrderParam>
class BSTBTreePolicy;

// src: PDB 1.10.155 (struct BSTHashMapTraits, its dependent types and the size)
template <class TMapKey, class TMapValue, class TPolicy>
struct BSTHashMapTraits
{
    typedef TMapKey KeyType;
    typedef TMapValue ValueType;
    typedef TPolicy PolicyType;
};

// src: PDB 1.10.155 (class BSTBTreePolicy, its base, members at their offsets, the nested Node, the constructor, SetAtImpl, QSizeImpl and QContainsKeyImpl)
template <class TMapKey, class TMapValue, class TEntry, class TAllocator, unsigned int NodeSizeParam, unsigned int NodeOrderParam>
class BSTBTreePolicy : protected TAllocator
{
public:
    struct Node
    {
        TEntry Entries[8];
        Node* pNodes[9];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy()
    {
        uiActiveEntry = 0;
        uiAllocatedSize = 8;
        pRoot = 0;
        pAvailNodes = 0;
        Node* pNewNode = static_cast<Node*>(Allocate(NodeSizeParam));
        pNewNode->uiUsedEntries = 0;
        pNewNode->pNodes[0] = 0;
        pRoot = pNewNode;
    }

    typedef TEntry EntryType;

    ~BSTBTreePolicy();
    bool SetAtImpl(const TMapKey& arKey, const TMapValue& arValue);
    unsigned int QSizeImpl() const { return uiActiveEntry; }

    bool QContainsKeyImpl(const TMapKey& arKey) const
    {
        if (!pRoot)
            return false;

        const Node* pNode = pRoot;
        do
        {
            unsigned int uiUsedEntries = pNode->uiUsedEntries;
            unsigned int uiLo = 0;
            unsigned int uiHi = uiUsedEntries;
            while (uiLo < uiHi)
            {
                unsigned int uiMid = (uiLo + uiHi) / 2;
                if (arKey <= pNode->Entries[uiMid].Elem)
                    uiHi = uiMid;
                else
                    uiLo = uiMid + 1;
            }
            if (uiHi < uiUsedEntries && pNode->Entries[uiHi].Elem == arKey)
                return true;
            pNode = pNode->pNodes[uiHi];
        } while (pNode);
        return false;
    }

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PDB 1.10.155 (class BSTHashMapBase, its bases, QContainsKey, SetAt, QSize and ForEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::PolicyType
{
public:
    typedef typename TTraits::PolicyType PolicyType;
    typedef typename PolicyType::Node Node;

    BSTHashMapBase() {}

    bool QContainsKey(const typename TTraits::KeyType& arKey) const { return this->QContainsKeyImpl(arKey); }
    bool SetAt(const typename TTraits::KeyType& arKey, const typename TTraits::ValueType& arValue) { return this->SetAtImpl(arKey, arValue); }
    unsigned int QSize() const { return this->QSizeImpl(); }

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const;
};

// src: PDB 1.10.155 (class BSTBTree, its base BSTHashMapBase)
template <class TMapKey, class TMapValue, class TEntry, class TAllocator, unsigned int NodeSizeParam, unsigned int NodeOrderParam>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<TMapKey, TMapValue, BSTBTreePolicy<TMapKey, TMapValue, TEntry, TAllocator, NodeSizeParam, NodeOrderParam> > >
{
public:
    BSTBTree() {}
};

// The lambda of GatherConstrainedSystemBodiesHelper, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
struct Lambda_141d905c0
{
    hkArray<hknpBodyId, hkContainerHeapAllocator>& arConstrainedBodiesA;
    bhkPhysicsSystem* pphysicsSystem;
    const hknpBodyId aBodyId;

    BSContainer::ForEachResult operator()(unsigned int auiSystemBodyIdx) const;
};

// src: PDB 1.10.155 (class BSTScrapSet, the nested Entry and SetForEachConstShimFunctor, Map, the constructor, GetIsElement, AddElement, AddElementUnique and ForEach)
template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;

        const T& QKey() const { return Elem; }
        const T& QValue() const { return Elem; }
    };

    template <class TFunctor>
    class SetForEachConstShimFunctor
    {
    public:
        SetForEachConstShimFunctor(const TFunctor& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const T& arKey, const T& arValue) const
        {
            return rFunctor(arKey);
        }

        const TFunctor& rFunctor;
    };

    BSTScrapSet() {}

    unsigned int QSize() const { return Map.QSize(); }
    bool GetIsElement(const T& arElem) const { return Map.QContainsKey(arElem); }
    bool AddElement(const T& arElem) { return Map.SetAt(arElem, arElem); }

    bool AddElementUnique(const T& arElem)
    {
        if (GetIsElement(arElem))
            return false;
        AddElement(arElem);
        return true;
    }

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        Map.ForEach(SetForEachConstShimFunctor<TFunctor>(arFunctor));
    }

    BSTBTree<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

BSContainer::ForEachResult BSTBTreePolicy_IterateNode(const BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node* apNode, const BSTScrapSet<unsigned int>::SetForEachConstShimFunctor<Lambda_141d905c0>& arFunctor); // BSTBTreePolicy<...>::IterateNode<...>

template <class TTraits>
template <class TFunctor>
void BSTHashMapBase<TTraits>::ForEach(const TFunctor& arFunctor) const
{
    typedef typename TTraits::PolicyType PolicyType;
    typedef typename PolicyType::Node Node;

    if (QSize() > 1)
    {
        const Node* pRootNode = this->pRoot;
        if (pRootNode)
        {
            unsigned int uiUsedEntries = pRootNode->uiUsedEntries;
            if (uiUsedEntries != 0)
            {
                const typename PolicyType::EntryType* pEntry = pRootNode->Entries;
                Node* const* pNodes = pRootNode->pNodes;
                do
                {
                    if (*pNodes && BSTBTreePolicy_IterateNode(*pNodes, arFunctor) != BSContainer::Continue)
                        return;
                    if (arFunctor(pEntry->QKey(), pEntry->QValue()) != BSContainer::Continue)
                        return;
                    ++pEntry;
                    ++pNodes;
                    --uiUsedEntries;
                } while (uiUsedEntries != 0);

                if (*pNodes)
                    BSTBTreePolicy_IterateNode(*pNodes, arFunctor);
            }
        }
    }
}

namespace
{
    // src: PC_PDB_2019 0x141d90260
    void GatherConstrainedSystemBodiesHelper(const hknpBSWorld& arWorld, hknpBodyId aBodyId, hkArray<hknpBodyId, hkContainerHeapAllocator>& arConstrainedBodiesA)
    {
        bhkNPCollisionObject* pNPCollisionObject = bhkNPCollisionObject::Getbhk(&arWorld, aBodyId);
        if (!pNPCollisionObject)
            return;
        bhkPhysicsSystem* pPhysicsSystem = pNPCollisionObject->spSystem.m_pObject;
        if (!pPhysicsSystem)
            return;

        BSTScrapSet<unsigned int> bodyIdxSet;
        unsigned int uiNumConstraints = pPhysicsSystem->bhkPhysicsSystem_GetNumConstraintCinfo();
        bodyIdxSet.AddElement(pNPCollisionObject->QSystemBodyIdx());

        bool bChanged;
        do
        {
            bChanged = false;
            for (unsigned int uiConstraint = 0; uiConstraint < uiNumConstraints; ++uiConstraint)
            {
                const hknpConstraintCinfo& arCinfo = pPhysicsSystem->bhkPhysicsSystem_GetConstraintCinfo(uiConstraint);
                if (bodyIdxSet.GetIsElement(arCinfo.m_bodyA.value()) && arCinfo.m_bodyB.value() != 0x7fffffff && !bodyIdxSet.GetIsElement(arCinfo.m_bodyB.value()))
                {
                    bodyIdxSet.AddElement(arCinfo.m_bodyB.value());
                    bChanged = true;
                }
                else if (bodyIdxSet.GetIsElement(arCinfo.m_bodyB.value()) && arCinfo.m_bodyA.value() != 0x7fffffff && !bodyIdxSet.GetIsElement(arCinfo.m_bodyA.value()))
                {
                    bodyIdxSet.AddElement(arCinfo.m_bodyA.value());
                    bChanged = true;
                }
            }
        } while (bChanged);

        if (bodyIdxSet.QSize() > 1)
        {
            Lambda_141d905c0 lambda = { arConstrainedBodiesA, pPhysicsSystem, aBodyId };
            bodyIdxSet.ForEach(lambda);
        }
    }
}
}   // namespace f4m_141d90260

// @f4 0x141d90830
// `anonymous namespace'::TraverseScenegraphUpdateBodyVelocities   bhkutilfunctions.cpp:1283
namespace f4m_141d90840 {
// src: PC_PDB_2019 0x141d90840

namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            hkInt32 i[4];
            __m128 v;
        };
    };
    struct XMVECTORF32
    {
        union
        {
            float f[4];
            __m128 v;
        };
    };
    extern const XMVECTORI32 g_XMMask3;
    extern const XMVECTORF32 g_XMIdentityR3;

    __forceinline __m128 XMVectorAndInt(__m128 V1, __m128 V2) { return _mm_and_ps(V1, V2); }
    __forceinline __m128 XMVectorOrInt(__m128 V1, __m128 V2)
    {
        __m128i V = _mm_or_si128(_mm_castps_si128(V1), _mm_castps_si128(V2));
        return reinterpret_cast<__m128 *>(&V)[0];
    }
    __forceinline __m128 XMVectorMultiply(__m128 V1, __m128 V2) { return _mm_mul_ps(V1, V2); }
}

extern __m128 vBS2HkScaleSC_f;   // vBS2HkScaleSC
extern float bhkWorld_fPhysicsUpdateTimeS;    // hard keyframe time step

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class __declspec(align(16)) NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& arSrc)
    {
        _mm_store_ps(entry[0], _mm_load_ps(arSrc.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(arSrc.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(arSrc.entry[2]));
    }
    float entry[3][4];
};

class __declspec(align(16)) NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}
    NiTransform(const NiTransform& arSrc) : m_Rotate(arSrc.m_Rotate), m_fScale(1.0f)
    {
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&arSrc.m_Translate.x));
    }

    NiTransform operator*(const NiTransform& arXform) const;

    NiMatrix3 m_Rotate;      // 00
    NiPoint3 m_Translate;    // 30
    float m_fScale;          // 3C
};

class NiNode;

class NiObject : public NiRefObject
{
public:
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual NiNode* IsNode();   // +0x20
};

class NiObjectNET : public NiObject
{
public:
    hkUint8 m_pad10[0x28 - 0x10];
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                  // 28
    NiTransform m_kLocal;                // 30
    NiTransform m_kWorld;                // 70
    hkUint8 m_padB0[0x108 - 0xb0];
    hkUint64 m_uFlags;                   // 108
    bool GetBit45() const { return (m_uFlags >> 45) & 1; }
    hkUint8 m_pad110[0x120 - 0x110];
};

class NiNode : public NiAVObject
{
public:
    hkUint8 m_pad120[0x128 - 0x120];
    NiAVObject** m_pChildren;            // 128
    hkUint16 m_usCapacity;               // 130
    hkUint16 m_usSize;                   // 132
};

class hknpBSWorld
{
public:
    void hknpBSWorld_markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    bhkAutoWorldMark(hknpBSWorld* apWorld, MarkType aeMark) : pWorld(apWorld), eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Mark();
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
            Unmark();
    }

    bhkAutoWorldMark& operator=(bhkAutoWorldMark&& arRhs)
    {
        if (pWorld != arRhs.pWorld)
        {
            if (pWorld)
            {
                Unmark();
                pWorld = 0;
                eMark = kNone;
            }
            pWorld = arRhs.pWorld;
            eMark = arRhs.eMark;
            arRhs.pWorld = 0;
            arRhs.eMark = kNone;
        }
        return *this;
    }

    void Mark()
    {
        if (eMark == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    void Unmark()
    {
        if (eMark == kRead)
            pWorld->hknpBSWorld_unmarkForRead();
        else
            pWorld->hknpBSWorld_unmarkForWrite();
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    bool IsBodyKeyframed() const;
    bool IsBodyFirstAttachedToMotion() const;
    hknpBSWorld* bhkNPCollisionObject_AccessWorld();   // AccessWorld
    bool ApplyHardKeyframe(const hkTransformf& arTransform, float afTimeStep);
};

namespace
{
void TraverseScenegraphUpdateBodyVelocities(NiAVObject* apAVObject, const NiTransform& arParentWorldTransform, bhkAutoWorldMark& aWriteMark)
{
    if (apAVObject)
    {
        NiTransform worldTransf = apAVObject->GetBit45() ? arParentWorldTransform : arParentWorldTransform * apAVObject->m_kLocal;

        bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apAVObject);
        if (pCollision && pCollision->IsBodyKeyframed() && pCollision->IsBodyFirstAttachedToMotion())
        {
            hkTransformf xform;
            xform.getColumn(0).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(worldTransf.m_Rotate.entry[0]), DirectX::g_XMMask3.v);
            xform.getColumn(1).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(worldTransf.m_Rotate.entry[1]), DirectX::g_XMMask3.v);
            xform.getColumn(2).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(worldTransf.m_Rotate.entry[2]), DirectX::g_XMMask3.v);
            xform.getTranslation().m_quad = DirectX::XMVectorOrInt(DirectX::XMVectorMultiply(_mm_load_ps(&worldTransf.m_Translate.x), vBS2HkScaleSC_f), DirectX::g_XMIdentityR3.v);

            aWriteMark = bhkAutoWorldMark(pCollision->bhkNPCollisionObject_AccessWorld(), bhkAutoWorldMark::kWrite);
            pCollision->ApplyHardKeyframe(xform, bhkWorld_fPhysicsUpdateTimeS);
        }

        NiNode* pNode = apAVObject->IsNode();
        if (pNode)
        {
            unsigned int uiCount = pNode->m_usSize;
            for (unsigned int i = 0; i < uiCount; ++i)
                TraverseScenegraphUpdateBodyVelocities(pNode->m_pChildren[i], worldTransf, aWriteMark);
        }
    }
}
}
}   // namespace f4m_141d90840

// @f4 0x141d91260
// BSTScatterTableKernel<BSTScatterTableTraits<`anonymous namespace'::MaterialData,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<`anonymous namespace'::MaterialData>,BST   bstscattertable.h:438
namespace f4m_141d91270 {
struct MaterialData_141d91270 {
    uint32_t a;
    uint32_t b;
};

struct ScatterEntry_141d91270 {
    MaterialData_141d91270 key;
    uint16_t value;
    ScatterEntry_141d91270* next;
    ScatterEntry_141d91270(const MaterialData_141d91270& newKey, const uint16_t& newValue, ScatterEntry_141d91270* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141d91270;
extern ScatterEntry_141d91270* BSTScatterTableKernel_GetNewEntry(ScatterTable_141d91270* table, ScatterEntry_141d91270* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, MaterialData_141d91270 key, uint32_t seed);

struct ScatterTable_141d91270 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d91270* sentinel;
    bool SetAt(ScatterEntry_141d91270* entries, uint32_t hash, const MaterialData_141d91270* key, const uint16_t* value);
};

// src: PC_PDB_2019 0x141d91270
bool ScatterTable_141d91270::SetAt(ScatterEntry_141d91270* entries, uint32_t hash, const MaterialData_141d91270* key, const uint16_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141d91270* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141d91270(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141d91270* cur = entry;
            do {
                if (cur->key.a == key->a && cur->key.b == key->b) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141d91270* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_141d91270* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141d91270(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141d91270), entry, sizeof(ScatterEntry_141d91270));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141d91270(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d91270

// @f4 0x141d93ec0
// `anonymous namespace'::CombinedData::AddShape   bhkutilfunctions.cpp:1418
namespace f4m_141d93ed0 {
struct hknpShapeCollector;

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() {
        m_key = 0xffffffff;
        m_size = 0;
    }
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeKeyIteratorState {
    hknpShapeKeyIteratorState() : m_path(), m_node(0), m_index(0) {}
    hknpShapeKeyPath m_path;
    const void *m_node;
    int m_index;
};

template <class T> class hkRelArray {
  public:
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
    const T *begin() const {
        return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
    }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
  public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void unresolved_vfunc_06();
    virtual void unresolved_vfunc_07();
    virtual void unresolved_vfunc_08();
    virtual void unresolved_vfunc_09();
    virtual void unresolved_vfunc_0a();
    virtual void unresolved_vfunc_0b();
    virtual void unresolved_vfunc_0c();
    virtual void unresolved_vfunc_0d();
    virtual void unresolved_vfunc_0e();
    virtual void unresolved_vfunc_0f();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual int getNextShapeKeys(hknpShapeKey *keysOut, int maxKeys, hknpShapeKey previousKey,
                                 hknpShapeKeyIteratorState *state) const;
    virtual int getLeafShapes(const hknpShapeKey *keys, int numKeys,
                              hknpShapeCollector *collector) const;

    hkUint16 m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    void *m_properties;
};

class hknpConvexShape : public hknpShape {
  public:
    char m_convexData[8];
    hkRelArray<hkVector4f> m_vertices;
};

class hknpScaledConvexShapeBase : public hknpShape {
  public:
    char m_padding[8];
    const hknpConvexShape *m_childShape;
    hkVector4f m_scale;
};

struct hknpShapeInstance {
    hknpShapeInstance()
        : m_transform(hkTransformf::getIdentity()), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>()),
          m_shape(0), m_shapeTag(0xffff), m_destructionTag(0xffff) {
        m_transform.getColumn(0).setInt24W(64);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
    }
    bool isEmpty() const { return m_freeSlot.m_isFree != 0; }
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape *m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    union {
        hkUint8 m_padding[30];
        struct {
            hkUint32 m_next;
            hkUint8 m_isFree;
        } m_freeSlot;
    };
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpCompoundShape : public hknpShape {
  public:
    int getCapacity() const { return m_instances.getSize(); }
    bool isAllocated(hknpShapeInstanceId id) const { return !m_instances[id.value()].isEmpty(); }
    __forceinline void getAllInstanceIds(hkArray<hknpShapeInstanceId> &instanceIdsOut) const {
        const int capacity = getCapacity();
        instanceIdsOut.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            if (isAllocated(hknpShapeInstanceId(i))) {
                instanceIdsOut.pushBackUnchecked(hknpShapeInstanceId(i));
            }
        }
    }
    hkUint32 m_shapeTagCodecInfo;
    hkAabb m_aabb;
    hkVector4f m_boundingSphere;
    hkArray<hknpShapeInstance> m_instances;
};

class hknpTriangleShape : public hknpShape {
  public:
    hkVector4f *getVertices() { return m_vertices.begin(); }
    hkVector4f *getPlanes() { return m_planes.begin(); }

    __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                    const hkVector4f &d) {
        hkVector4f *vertices = getVertices();
        hkVector4f *planes = getPlanes();
        hkVector4f normal;
        hkVector4Util::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        hkVector4f plane;
        plane.setXYZ_W(normal, -a.dot<3>(normal));
        plane.mul(invLength);
        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = d;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(3);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    char m_convexData[8];
    hkRelArray<hkVector4f> m_vertices;
    char m_polytopeData[0xc];
    hkRelArray<hkVector4f> m_planes;
};

class hknpInplaceTriangleShape {
  public:
    hknpInplaceTriangleShape(hkReal radius);
    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeCollector {
    enum { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    hknpShapeCollector(hknpTriangleShape *prototype)
        : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf &transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_shapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags = SCALE_IDENTITY;
        if (transform.getRotation().isApproximatelyEqualSimd(
                hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                                       hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= IS_IDENTITY;
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags & TRIANGLES) {
            hknpTriangleShape *triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1],
                                   m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags = triangleFlags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(triangleFlags & 0x1000)) {
                hkVector4f *vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
        }
        m_shapeTagOut = m_shapeTags[index];
    }

    __forceinline const hknpShape *getShape(int index) {
        if (!m_shapeOut) {
            prepareShape(index);
        }
        return m_shapeOut;
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape *m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape *>(&m_inplaceTriangle)),
          m_inplaceTriangle(0.01f) {}
    char m_leafData[0xc50 - 0x440];
    hknpInplaceTriangleShape m_inplaceTriangle;
};

template <class T> class hkLocalArray : public hkArray<T> {
  public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T *m_localMemory;
    int m_initialCapacity;
};

struct MaterialData {
    hkUint32 m_material;
    hkUint32 m_filterInfo;
};

struct CombinedData {
    struct Triangle {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
        int m_a, m_b, m_c, m_material;
    };
    hkArray<MaterialData> m_materials;
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    hkArray<hknpShapeInstance> m_instances;
};

// The last argument points to the material that the recursive call copies by value.
extern void GetMaterial(class hknpShape const *apParentShape, class hknpShape const *apChildShape,
                          unsigned short aShapeTag, unsigned int aRootFilterInfo,
                          MaterialData &arMaterialOut);
extern void hknpShapeInstance_getFullTransform(hknpShapeInstance const *self, class hkTransformf &transformOut);
// The index lookup receives the combined data and the address of that same material.
extern unsigned short CombinedData_GetMaterialIndex(CombinedData *self, const MaterialData &arMaterial);
// The scale mode travels as a 32-bit integer in the third argument.
extern void hknpShapeInstance_setScale(hknpShapeInstance *self, class hkVector4f const &scale, int mode);
extern void hknpShapeInstance_setTransform(hknpShapeInstance *self, class hkTransformf const &transform);
extern void hknpShapeInstance_setShape(hknpShapeInstance *self, class hknpShape const *shape);

void CombinedData_AddShape(CombinedData *data, const hknpShape *apShape, const hkTransformf &arTransform,
                   unsigned aRootFilterInfo, MaterialData material) {
    if (!apShape)
        return;

    enum ShapeType {
        TRIANGLE = 4,
        COMPRESSED_MESH = 5,
        STATIC_COMPOUND = 7,
        DYNAMIC_COMPOUND = 8,
        SCALED_CONVEX = 11
    };
    switch (apShape->getType()) {
    case COMPRESSED_MESH: {
        hknpShapeKey shapeKey = 0xffffffff;
        for (int more =
                 apShape->getNextShapeKeys(&shapeKey, 1, 0xffffffff, &hknpShapeKeyIteratorState());
             more && shapeKey != 0xffffffff;
             more = apShape->getNextShapeKeys(&shapeKey, 1, shapeKey, &hknpShapeKeyIteratorState())) {
            hknpShapeCollectorWithInplaceTriangle collector;
            collector.reset(arTransform, 10);
            apShape->getLeafShapes(&shapeKey, 1, &collector);
            const hknpShape *child = collector.getShape(0);
            GetMaterial(apShape, child, collector.m_shapeTagOut, aRootFilterInfo, material);
            CombinedData_AddShape(data, collector.m_shapeOut, collector.m_transformOut, aRootFilterInfo,
                          material);
        }
        break;
    }
    case STATIC_COMPOUND:
    case DYNAMIC_COMPOUND: {
        hkLocalArray<hknpShapeInstanceId> instanceIds(16);
        const hknpCompoundShape *compound = static_cast<const hknpCompoundShape *>(apShape);
        compound->getAllInstanceIds(instanceIds);
        for (hknpShapeInstanceId id : instanceIds) {
            const hknpShapeInstance &instance = compound->m_instances[id.value()];
            hkTransformf local, world;
            hknpShapeInstance_getFullTransform(&instance, local);
            world.setMul(arTransform, local);
            GetMaterial(apShape, instance.m_shape, instance.m_shapeTag, aRootFilterInfo, material);
            CombinedData_AddShape(data, instance.m_shape, world, aRootFilterInfo, material);
        }
        break;
    }
    case TRIANGLE: {
        const hknpConvexShape *triangle = static_cast<const hknpConvexShape *>(apShape);
        int base = data->m_vertices.getSize();
        for (int i = 0; i < 4; ++i) {
            data->m_vertices.expandOne().setTransformedPos(arTransform,
                                                           triangle->m_vertices.begin()[i]);
        }
        int materialIndex = CombinedData_GetMaterialIndex(data, material);
        CombinedData::Triangle &face = data->m_triangles.expandOne();
        face.m_a = base;
        face.m_b = base + 1;
        face.m_c = base + 2;
        face.m_material = materialIndex;
        break;
    }
    case 0:
    case 1:
    case 2:
    case 3:
    case SCALED_CONVEX: {
        hknpShapeInstance &instance = data->m_instances.expandOne();
        hkVector4f scale = hkVector4f::getConstant<HK_QUADREAL_1>();
        if (!arTransform.getRotation().isOrthonormal()) {
            hkTransformf rigid;
            rigid.setTranslation(arTransform.getTranslation());
            hkVector4f x = arTransform.getColumn(0), y = arTransform.getColumn(1),
                       z = arTransform.getColumn(2);
            scale(0) = x.normalizeWithLength<3>().getReal();
            {
                hkSimdFloat32 squared;
                squared.setDot<3>(y, y);
                const hkSimdFloat32 inverse = squared.sqrtInverse();
                y.mul(inverse);
                scale(1) = _mm_cvtss_f32(_mm_mul_ps(squared.m_real, inverse.m_real));
            }
            scale(2) = z.normalizeWithLength<3>().getReal();
            rigid.getRotation().setCols(x, y, z);
            scale.setBroadcast<0>(scale);
            hknpShapeInstance_setScale(&instance, scale, 0);
            hknpShapeInstance_setTransform(&instance, rigid);
        } else {
            hknpShapeInstance_setTransform(&instance, arTransform);
        }
        instance.m_shapeTag = CombinedData_GetMaterialIndex(data, material);
        if (apShape->getType() == SCALED_CONVEX) {
            const hknpScaledConvexShapeBase *scaled =
                static_cast<const hknpScaledConvexShapeBase *>(apShape);
            hkVector4f combinedScale;
            combinedScale.setMul(scaled->m_scale, scale);
            hknpShapeInstance_setScale(&instance, combinedScale, 1);
            hknpShapeInstance_setShape(&instance, scaled->m_childShape);
        } else {
            hknpShapeInstance_setShape(&instance, apShape);
        }
        break;
    }
    }
}
}   // namespace f4m_141d93ed0
