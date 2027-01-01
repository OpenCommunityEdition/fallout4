#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkxTextureFile : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxTextureFile);
    static const hkClass &staticClass();
    hkxTextureFile(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_filename(flag), m_name(flag), m_originalFilename(flag) {}
    hkxTextureFile();
    virtual const hkClass *getClassType() const;
    bool equals(const hkxTextureFile *) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_filename;
    hkStringPtr m_name;
    hkStringPtr m_originalFilename;
};
