#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c80e40
// NiPSysCollider::SaveBinary   nipsyscollider.cpp:189
namespace f4m_141c80e50 {
// NiPSysCollider_SaveBinary: 189 bytes, NiPSysCollider, virtual function slot 30 (src: RTTI).

// The byte sink reached through the context object. src: virtual call at +0x30 on the
// object stored at context+0x3a0; its second member accumulates the returned byte count.
struct ColSink {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual size_t Write(const void* data, size_t size) = 0;

    size_t count; // +0x08
};

// The serialization context object (the second argument). src: virtual call at +0x58.
struct ColContext {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void WriteObject(void* object) = 0;

    char pad08[0x398];
    ColSink* sink; // +0x3a0
};

// NiPSysCollider stand-in, only the fields this routine touches.
struct Collider {
    char pad00[0x10];
    int f10;
    unsigned char b14;
    unsigned char b15;
    char pad16[2];
    void* p18;
    char pad20[0x10];
    void* p30;
    void* p38;
};

extern "C" void NiObject_SaveBinary(void* a, void* b);

inline void WriteByte(ColSink* sink, unsigned char value)
{
    sink->count += sink->Write(&value, 1);
}

void NiPSysCollider_SaveBinary(Collider* self, ColContext* ctx)
{
    ColSink* sink;

    NiObject_SaveBinary(self, ctx);

    sink = ctx->sink;
    sink->count += sink->Write(&self->f10, 4);

    WriteByte(ctx->sink, self->b14);
    WriteByte(ctx->sink, self->b15);

    ctx->WriteObject(self->p18);
    ctx->WriteObject(self->p30);
    ctx->WriteObject(self->p38);
}
}   // namespace f4m_141c80e50

// @f4 0x141c81010
// NiPSysCollider::Resolve   nipsyscollider.cpp:46
namespace f4m_141c81020 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void* unknown140(double first, double second, double third, uint16_t value, void* pointer);
};

struct Container
{
    uint8_t unknown000[0x38];
    Object* object;
};

void* NiPSysCollider_Resolve(Container* container, double first, double second, double third, uint16_t value, void* pointer)
{
    Object* object = container->object;
    if (object != nullptr)
    {
        void* result = object->unknown140(first, second, third, value, pointer);
        if (result != nullptr)
            return result;
    }
    return nullptr;
}
}   // namespace f4m_141c81020

// @f4 0x141c81100
// NiPSysCollider::ProcessClone   nipsyscollider.cpp:102
namespace f4m_141c81110 {
class NiCloningProcess;
class NiObject;
class NiAVObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct NiRTTI;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &);
  long m_uiRefCount;
};

extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);
extern void NiObject_ProcessClone(NiObject *self, NiCloningProcess &kCloning);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *const &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class NiPSysSpawnModifier : public NiObject {};
class NiPSysColliderManager : public NiObject {};
class NiPSysCollider : public NiObject {
  float m_fBounce;
  bool m_bSpawnOnCollide, m_bDieOnCollide;
  NiPSysSpawnModifier *m_pkSpawnModifier;
  float m_kCollisionPoint[3], m_fCollisionTime;
  NiPSysColliderManager *m_pkManager;
  NiPSysCollider *m_spNext;

public:
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141c81110
void NiPSysCollider::ProcessClone(NiCloningProcess &kCloning) {
  NiObject_ProcessClone(this, kCloning);
  NiObject *clone = 0;
  kCloning.Lookup(this, clone);
  NiPSysCollider *dest = static_cast<NiPSysCollider *>(clone);
  if (m_pkSpawnModifier) {
    if (kCloning.Lookup(m_pkSpawnModifier, clone))
      dest->m_pkSpawnModifier = static_cast<NiPSysSpawnModifier *>(clone);
    else
      dest->m_pkSpawnModifier = m_pkSpawnModifier;
  }
  if (m_pkManager) {
    if (kCloning.Lookup(m_pkManager, clone))
      dest->m_pkManager = static_cast<NiPSysColliderManager *>(clone);
    else
      dest->m_pkManager = m_pkManager;
  }
  if (m_spNext)
    m_spNext->ProcessClone(kCloning);
}
}   // namespace f4m_141c81110

// @f4 0x142af41b0
// `dynamic initializer for 'NiPSysCollider::ms_RTTI''   nipsyscollider.cpp:25
namespace f4m_142af41c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysCollider_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysCollider type by name.  src: STRING "NiPSysCollider"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysCollider_ms_RTTI, "NiPSysCollider", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af41c0
