#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"

class hkClass;
class hknpBody;
class hknpShape;
struct hkInternalClassMember;
struct hknpQueryFilterData;
struct hknpShapeTagPathEntry;

class hknpShapeTagCodec : public hkReferencedObject {
public:
    enum Type {
        TYPE_NULL,
        TYPE_MATERIAL_PALETTE,
        TYPE_UFM,
        TYPE_USER,
    };
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *, hknpQueryFilterData *) const;
    virtual void decode(unsigned short, hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpShapeTagCodec(hknpShapeTagCodec::Type);
    void decode(const hknpShapeTagPathEntry *, int, unsigned short, hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;
    void decodeImpl(const hknpShapeTagPathEntry *, int, unsigned short, hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;
    static const hkInternalClassMember Members[0];
    hkEnum<hknpShapeTagCodec::Type, unsigned char> m_type;  // 0x10
};
