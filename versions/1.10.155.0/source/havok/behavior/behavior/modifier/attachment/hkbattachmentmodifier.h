#pragma once
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbAttachmentModifier;
class hkbAttachmentSetup;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbHandle;
class hkbNode;
class hkbSymbolIdMap;
struct hkInternalClassMember;
struct hkbAttachmentInstance;

class hkbAttachmentModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbAttachmentModifier(hkFinishLoadedObjectFlag);
protected:
    hkbAttachmentModifier(const hkbAttachmentModifier &);
public:
    hkbAttachmentModifier();
    virtual ~hkbAttachmentModifier();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    void setAttachmentSetup(hkbAttachmentSetup *);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
private:
    void attach(const hkbContext &);
    void detach(const hkbContext &);
    void sendEventToCharacter(const hkbContext &, const hkbEventProperty &, hkbSymbolIdMap *, hkbCharacter *);
public:
    static const hkInternalClassMember Members[0];
    hkbEventProperty m_sendToAttacherOnAttach;  // 0x58
    hkbEventProperty m_sendToAttacheeOnAttach;  // 0x68
    hkbEventProperty m_sendToAttacherOnDetach;  // 0x78
    hkbEventProperty m_sendToAttacheeOnDetach;  // 0x88
    hkRefPtr<hkbAttachmentSetup> m_attachmentSetup;  // 0x98
    hkbHandle * m_attacherHandle;  // 0xa0
    hkbHandle * m_attacheeHandle;  // 0xa8
    int m_attacheeLayer;  // 0xb0
private:
    hkRefPtr<hkReferencedObject> m_attacheeRB;  // 0xb8
    hkEnum<hkbRigidBodySetup::Type, unsigned char> m_oldMotionType;  // 0xc0
    int m_oldFilterInfo;  // 0xc4
    hkbAttachmentInstance * m_attachment;  // 0xc8
};
