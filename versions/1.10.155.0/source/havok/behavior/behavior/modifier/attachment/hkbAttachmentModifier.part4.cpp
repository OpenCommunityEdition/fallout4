#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141eca9b0
// hkbAttachmentModifier::hkbAttachmentModifier   hkbattachmentmodifier.cpp:55
namespace f4m_141eca9c0 {
// src: PC_PDB_2019 0x141eca9c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkbAttachmentInstance;
class hkbHandle;
enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkbEventProperty
{
    hkbEventProperty() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_68
{
    hkbEventProperty_68() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_78
{
    hkbEventProperty_78() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_88
{
    hkbEventProperty_88() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkRefPtr_hkbAttachmentSetup
{
    hkRefPtr_hkbAttachmentSetup() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkReferencedObject
{
    hkRefPtr_hkReferencedObject() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char
{
    hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char() : unk00((uint8_t)0xff) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

class hkbAttachmentModifier : public hkbModifier
{
public:
    hkbAttachmentModifier();

    hkbEventProperty m_sendToAttacherOnAttach;   // 58 hkbEventProperty
    hkbEventProperty_68 m_sendToAttacheeOnAttach;   // 68 hkbEventProperty
    hkbEventProperty_78 m_sendToAttacherOnDetach;   // 78 hkbEventProperty
    hkbEventProperty_88 m_sendToAttacheeOnDetach;   // 88 hkbEventProperty
    hkRefPtr_hkbAttachmentSetup m_attachmentSetup;   // 98 hkRefPtr<hkbAttachmentSetup>
    hkbHandle* m_attacherHandle;   // A0
    hkbHandle* m_attacheeHandle;   // A8
    int m_attacheeLayer;   // B0
    hkRefPtr_hkReferencedObject m_attacheeRB;   // B8 hkRefPtr<hkReferencedObject>
    hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char m_oldMotionType;   // C0 hkEnum<enum hkbRigidBodySetup::Type,unsigned char>
    int m_oldFilterInfo;   // C4
    hkbAttachmentInstance* m_attachment;   // C8
};

hkbAttachmentModifier::hkbAttachmentModifier()
    : hkbModifier((hkbNodeType)0x40), m_sendToAttacherOnAttach(), m_sendToAttacheeOnAttach(), m_sendToAttacherOnDetach(), m_sendToAttacheeOnDetach(), m_attachmentSetup(), m_attacherHandle(0), m_attacheeHandle(0), m_attacheeLayer((int)0xffffffff), m_attacheeRB(), m_oldMotionType(), m_oldFilterInfo(0), m_attachment(0)
{
}
}   // namespace f4m_141eca9c0

// @f4 0x141ecb730
// hkbAttachmentModifier::detach   hkbattachmentmodifier.cpp:269
namespace f4m_141ecb740 {
class hkbCharacter;
class hkbRagdollDriver;
class hkbSymbolIdMap;
class hkbEventPayload;
class hkbNode;

class hkbEventBase {
public:
    hkbEventBase() {}
    hkbEventBase(const hkbEventBase& other) : m_id(other.m_id), m_payload(other.m_payload) {}

    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase {
};

class hkbEvent : public hkbEventBase {
public:
    // Q14: the payload is stored before the id
    hkbEvent(int id, hkbNode* sender, hkbEventPayload* payload)
    {
        m_payload = payload;
        m_id = id;
        m_sender = sender;
    }

    hkbEvent(const hkbEvent& other) : hkbEventBase(other), m_sender(other.m_sender) {}

    hkbNode* m_sender;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
    void removeAttachedRigidBody(hkReferencedObject* body);
};

class hkbCharacter : public hkReferencedObject {
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    hkbRagdollDriver* m_ragdollDriver;
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void markForWrite();
    virtual void unmarkForWrite();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual hkBool isRigidBodyInWorld(hkReferencedObject* body);
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual int getMotionType(hkReferencedObject* body);
    virtual void setMotionType(hkReferencedObject* body, int motionType, int activation);
    virtual void unkB8();
    virtual void setCollisionFilterInfo(hkReferencedObject* body, int filterInfo);
};

class hkbBehaviorGraph {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    hkbSymbolIdMap* m_eventIdMap;
};

struct hkbAttachmentInstance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    hkbCharacter* m_attacher;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkbCharacter* m_attachee;
};

class hkbAttachmentManager {
public:
    unsigned int detach(hkbAttachmentInstance* attachment, bool immediate);
};

class hkbAttachmentSetup : public hkReferencedObject {
public:
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    unsigned char m_keepMotionType;
};

class hkbContext {
public:
    hkbPhysicsInterface* getPhysicsInterface() const;
    hkbAttachmentManager* getAttachmentManager() const;
    void sendEventToCharacter(hkbEvent event, hkbCharacter* character, hkbSymbolIdMap* eventIdMap) const;

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkbModifier : public hkReferencedObject {
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

class hkbAttachmentModifier : public hkbModifier {
private:
    void detach(const hkbContext& context);

    hkbEventProperty m_sendToAttacherOnAttach;
    hkbEventProperty m_sendToAttacheeOnAttach;
    hkbEventProperty m_sendToAttacherOnDetach;
    hkbEventProperty m_sendToAttacheeOnDetach;
    hkRefPtr<hkbAttachmentSetup> m_attachmentSetup;
    void* m_attacherHandle;
    void* m_attacheeHandle;
    int m_attacheeLayer;
    hkRefPtr<hkReferencedObject> m_attacheeRB;
    unsigned char m_oldMotionType;
    int m_oldFilterInfo;
    hkbAttachmentInstance* m_attachment;
};

// src: PC_PDB_2019 0x141ecb740
void hkbAttachmentModifier::detach(const hkbContext& context)
{
    if (!m_attachment)
        return;

    hkbPhysicsInterface* physics = context.getPhysicsInterface();
    if (physics && m_attacheeRB) {
        // Q14: the character is read through a reference to its field
        hkbCharacter*& character = m_attachment->m_attachee;
        if (character) {
            hkbRagdollDriver* driver = character->m_ragdollDriver;
            if (driver)
                driver->removeAttachedRigidBody(m_attacheeRB);
        }

        if (physics->isRigidBodyInWorld(m_attacheeRB)) {
            physics->markForWrite();
            if (!m_attachmentSetup->m_keepMotionType && m_oldMotionType != 0xff
                && physics->getMotionType(m_attacheeRB) == 0)
                physics->setMotionType(m_attacheeRB, m_oldMotionType, 0);
            physics->setCollisionFilterInfo(m_attacheeRB, m_oldFilterInfo);
            physics->unmarkForWrite();
        }
        m_attacheeRB = 0;
    }

    hkbCharacter* attachee = m_attachment->m_attachee;
    hkbCharacter* attacher = m_attachment->m_attacher;
    if (context.getAttachmentManager()->detach(m_attachment, true)) {
        hkbSymbolIdMap* eventIdMap = context.m_behavior->m_eventIdMap;
        if (m_sendToAttacheeOnDetach.m_id != -1 && attachee)
            context.sendEventToCharacter(hkbEvent(m_sendToAttacheeOnDetach.m_id, 0, m_sendToAttacheeOnDetach.m_payload), attachee, eventIdMap);
        if (m_sendToAttacherOnDetach.m_id != -1 && attacher)
            context.sendEventToCharacter(hkbEvent(m_sendToAttacherOnDetach.m_id, 0, m_sendToAttacherOnDetach.m_payload), attacher, eventIdMap);
    }
    m_attachment = 0;
}
}   // namespace f4m_141ecb740

// @f4 0x141ecb950
// hkbAttachmentModifier::hkbAttachmentModifier   hkbattachmentmodifier.cpp:94
namespace f4m_141ecb960 {
// src: PC_PDB_2019 0x141ecb960 hkbAttachmentModifier::hkbAttachmentModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
struct hkHandlePtr { void* p; hkHandlePtr() : p(0) {} };
class hkbAttachmentModifier : public hkbModifier {
public:
  virtual ~hkbAttachmentModifier();
  char pad3[0x60];       // 0x58..0xb8
  hkHandlePtr m_attachment;    // 0xb8
  hkbAttachmentModifier(hkFinishLoadedObjectFlag f);
};
hkbAttachmentModifier::hkbAttachmentModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x40;
}
}   // namespace f4m_141ecb960

// @f4 0x141ecbbd0
// hkbAttachmentModifier::`scalar deleting destructor'
namespace f4m_141ecbbe0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAttachmentModifier_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ecbbe0(hkObj* self, uint32_t flags) {
    hkbAttachmentModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ecbbe0

// @f4 0x141ecbc40
// hkbAttachmentModifier::sendEventToCharacter   hkbattachmentmodifier.cpp:30
namespace f4m_141ecbc50 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

void hkbContext_sendEventToCharacter(void*, void*, void*, void*);

void hkbAttachmentModifier_sendEventToCharacter(void* apArg1, void* apArg2, Object* apArg3, void* apArg4, void* apArg5)
{
    StackObj20 tmp;
    if (apArg3->m0 != -1 && apArg5 != 0)
    {
        void* value = apArg3->m8;
        tmp.m0 = apArg3->m0;
        tmp.m10 = 0;
        tmp.m8 = value;
        hkbContext_sendEventToCharacter(apArg2, &tmp, apArg5, apArg4);
    }
}
}   // namespace f4m_141ecbc50
