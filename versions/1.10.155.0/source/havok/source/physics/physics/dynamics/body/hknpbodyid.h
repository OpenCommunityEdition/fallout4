#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkhandle.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
namespace hkTrait { template <int T> struct TraitBool; }

struct hknpBodyIdBaseDiscriminant {
};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {
    enum Preset {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0,
        NUM_PRESETS,
    };
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> & i);
    hknpBodyId(hknpBodyId::Preset i);
    hknpBodyId(int i);
    hknpBodyId(hkFinishLoadedObjectFlag i);
    hknpBodyId();
};

class hknpBodyReference : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpBodyReference(hkFinishLoadedObjectFlag);
    hknpBodyReference(hknpBodyId);
    static const hkInternalClassMember Members[0];
    hknpBodyId m_id;  // 0x10
};

struct hknpBodyIdPair {
    bool operator==(const hknpBodyIdPair &) const;
    char operator==(const hkTrait::TraitBool<1> &) const;
    bool operator<(const hknpBodyIdPair &) const;
    hknpBodyId m_bodyA;  // 0x0
    hknpBodyId m_bodyB;  // 0x4
};
