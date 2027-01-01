#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/scenedata/blob/hkxblob.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hkMeshSection;

class hkxBlobMeshShape : public hkMeshShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxBlobMeshShape);
    static const hkClass &staticClass();
    hkxBlobMeshShape(hkFinishLoadedObjectFlag flag) : hkMeshShape(flag), m_blob(flag), m_name(flag) {}
    hkxBlobMeshShape();
    virtual int getNumSections() const { return -1; }
    virtual void lockSection(int, unsigned char, hkMeshSection &) const {}
    virtual void unlockSection(const hkMeshSection &) const {}
    virtual const char *getName() const;
    virtual void setName(const char *);
    virtual const hkClass *getClassType() const;
    static const hkInternalClassMember Members[];
    hkxBlob m_blob;
    hkStringPtr m_name;
};
