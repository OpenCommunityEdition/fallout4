#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/util/hkstructurelayout.h"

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
    typedef hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> ObjectCopierFlags;
    virtual hkResult copyObject(const void *, const hkClass &, hkStreamWriter *, const hkClass &, hkRelocationInfo &);
protected:
    virtual unsigned int areMembersCompatible(const hkClassMember &, const hkClassMember &);
private:
    virtual const hkClass * lookupClass(const hkClass &);
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkObjectCopier(const hkStructureLayout &, const hkStructureLayout &, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    virtual ~hkObjectCopier();
    const hkStructureLayout & getLayoutOut() const;
    const hkStructureLayout & getLayoutIn() const;
private:
    void writeZero(hkOArchive &, const hkClassMember &, hkLocalArray<char> &);
    void saveBody(const void *, const hkClass &, hkOArchive &, const hkClass &, hkLocalArray<char> &);
    void saveExtras(const void *, const hkClass &, hkOArchive &, const hkClass &, int, int, hkRelocationInfo &, hkLocalArray<char> &, int);
protected:
    hkStructureLayout m_layoutIn;  // 0x10
    hkStructureLayout m_layoutOut;  // 0x14
    hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> m_flags;  // 0x18
    hkBool m_byteSwap;  // 0x1c
};
