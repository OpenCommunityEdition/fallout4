#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/util/hkstructurelayout.h"

class hkClass;
class hkClassMember;
class hkOArchive;
class hkRelocationInfo;
class hkStreamWriter;
struct hkResult;
template <class T> class hkLocalArray;

class hkObjectCopier : public hkReferencedObject {
public:
    enum ObjectCopierFlagBits {
        FLAG_NONE,
        FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED,
        FLAG_RESPECT_SERIALIZE_IGNORED,
    };
    typedef hkFlags<ObjectCopierFlagBits, unsigned int> ObjectCopierFlags;
    virtual hkResult copyObject(const void *, const hkClass &, hkStreamWriter *, const hkClass &, hkRelocationInfo &);
protected:
    virtual unsigned int areMembersCompatible(const hkClassMember &, const hkClassMember &);
private:
    virtual const hkClass *lookupClass(const hkClass &klass) { return &klass; }
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkObjectCopier);
    hkObjectCopier(const hkStructureLayout &, const hkStructureLayout &, hkFlags<ObjectCopierFlagBits, unsigned int>);
    virtual ~hkObjectCopier();
    const hkStructureLayout &getLayoutOut() const { return m_layoutOut; }
    const hkStructureLayout &getLayoutIn() const;
private:
    void writeZero(hkOArchive &, const hkClassMember &, hkLocalArray<char> &);
    void saveBody(const void *, const hkClass &, hkOArchive &, const hkClass &, hkLocalArray<char> &);
    void saveExtras(const void *, const hkClass &, hkOArchive &, const hkClass &, int, int, hkRelocationInfo &, hkLocalArray<char> &, int);
protected:
    hkStructureLayout m_layoutIn;
    hkStructureLayout m_layoutOut;
    hkFlags<ObjectCopierFlagBits, unsigned int> m_flags;
    hkBool m_byteSwap;
};
