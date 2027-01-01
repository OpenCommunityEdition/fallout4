#pragma once
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkserializable.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"

class CMigrationFilter;
class NiAVObject;
class NiCloningProcess;
class NiNode;
class NiRTTI;
class NiStream;
class bhkMigrationWorld;
class bhkSerializable;
class bhkShape;
class hkpCollidable;
class hkpShape;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkSimplePropertyValue;
template <class T> class NiTPrimitiveArray;

class hkWorldObjectCinfo : public hkSerializableCinfo {
public:
    enum BroadPhaseType {
        BROAD_PHASE_INVALID,
        BROAD_PHASE_ENTITY,
        BROAD_PHASE_PHANTOM,
        BROAD_PHASE_MAX_ID,
    };
    struct Property {
        Property();
        unsigned int m_key;
        unsigned int m_value;
    };
    hkWorldObjectCinfo() {
        m_collisionFilterInfo = 0;
        m_shape = 0;
        m_broadPhaseType = BROAD_PHASE_PHANTOM;
    }
    CMigrationFilter &GetCFilter();
    void WriteCInfo(NiStream &arStream) const;
    unsigned int m_collisionFilterInfo;
    const hkpShape *m_shape;
    hkEnum<BroadPhaseType, signed char> m_broadPhaseType;
    hkArray<Property, hkContainerHeapAllocator> m_properties;
};

class bhkWorldObject : public bhkRefObject {
public:
    enum FLAGS {
        WIND = 1,
        DYNAMIC,
        FIXEDCONSTRAINTS = 4,
        UNUSED_0 = 8,
        BATCH_ADD = 16,
        BATCH_REMOVE = 32,
        DISABLED = 64,
        UNUSED_1 = 128,
        STICKING_TARGET = 256,
        KEYFRAMED_BY_LOADEDAREABOUND = 512,
    };
    virtual bool ForceAdd(bhkMigrationWorld *apWorld) { return Add(apWorld); }
    virtual NiAVObject *CreateDisplayGeometry(NiNode *apNode);
    virtual void DestroyDisplayGeometry();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    bhkWorldObject() : iFlags(0), uiUnderwaterCount(0), uiWaterProcessingFrameCount(0) { ++iCount; }
    virtual ~bhkWorldObject();
    hkpWorldObject *Gethk() const { return static_cast<hkpWorldObject *>(phkObject); }
    hkpWorldObject *operator*() const { return Gethk(); }
    hkWorldObjectCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkWorldObjectCinfo &>(CreateCinfo(bc));
    }
    const hkpCollidable *GetCollidable() const;
    hkpCollidable *GetCollidableRw();
    CMigrationFilter GetCollisionFilter() const;
    void SetCollisionFilter(CMigrationFilter aiFilter);
    void UpdateCFilter();
    bool IsAddedToWorld() const;
    static bool HasProperty(hkpWorldObject *apObj, unsigned int aiKey);
    bool HasProperty(unsigned int) const;
    static void AddProperty(hkpWorldObject *apObj, unsigned int aiKey, hkSimplePropertyValue &arValue);
    void AddProperty(unsigned int aiKey, hkSimplePropertyValue &arValue) {
        AddProperty(static_cast<hkpWorldObject *>(phkObject), aiKey, arValue);
    }
    static void RemoveProperty(hkpWorldObject *apObj, unsigned int aiKey);
    void RemoveProperty(unsigned int aiKey) { RemoveProperty(static_cast<hkpWorldObject *>(phkObject), aiKey); }
    static hkSimplePropertyValue GetProperty(const hkpWorldObject *apObj, unsigned int aiKey);
    hkSimplePropertyValue GetProperty(unsigned int);
    void SetName(const char *);
    const char *GetName() const;
    hkpShape *GethkShape() const;
    bhkShape *GetShape() const;
    void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual const hkpWorld *GethkWorld() const;
    virtual hkpWorld *GethkWorldRw() const;
    virtual bool Add(bhkMigrationWorld *apWorld);
    static bhkWorldObject *Getbhk(const hkpWorldObject *apObj);
    static void SetAVObject(hkpWorldObject *pwo, NiAVObject *apObject, unsigned int aiKey);
    void SetAVObject(NiAVObject *apObject, unsigned int aiKey);
    static NiAVObject *GetAVObject(hkpWorldObject *apObj, unsigned int aiKey);
    NiAVObject *GetAVObject(unsigned int aiKey);
    void SetCollisionGroup(unsigned int aiGroup);
    void EnableCollision(bool abTF);
    virtual void PostLinkObject(NiStream &arStream);
    unsigned int GetFlags(unsigned int aiFlags) const { return iFlags & aiFlags; }
    void SetFlags(unsigned int aiFlags, bool abTF) {
        if (abTF)
            iFlags |= static_cast<unsigned short>(aiFlags);
        else
            iFlags &= ~static_cast<unsigned short>(aiFlags);
    }
    void ClearFlags(unsigned int aiFlags) { iFlags &= ~static_cast<unsigned short>(aiFlags); }
    bool QFlags(unsigned int aiFlags) const { return (aiFlags & iFlags) != 0; }
    bool QIsUnderwater() const;
    void SetUnderwater(bool abValue);
    void SetWaterProcessingFrameCount(unsigned int);
    unsigned int QWaterProcessingFrameCount() const;
protected:
    virtual void Link(bool abAttach);
    void CopyCinfo(hkWorldObjectCinfo &arInfo);
    void AddbhkShapeRef();
    void RembhkShapeRef();
    const hkpCollidable *GetCollidableNoMark() const;
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
protected:
    unsigned short iFlags;
    unsigned short uiUnderwaterCount;
    unsigned int uiWaterProcessingFrameCount;
};
