#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/common/serialize/serialize/platform/hkplatformobjectwriter.h"

class hkClass;
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkReferencedObject;
class hkStreamReader;
class hkStreamWriter;
class hkStructureLayout;
class hkVtableClassRegistry;
struct hkContainerHeapAllocator;
template <class BITS, class STORAGE> class hkFlags;
template <class KEY, class VAL, class Allocator> class hkPointerMap;
template <class T, class Allocator> class hkArray;
namespace hkSerializeUtil { struct ErrorDetails; }

class hkObjectSerialize {
public:
    struct LocalFixup {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LocalFixup);
        int fromOffset;
        int toOffset;
    };
    struct GlobalFixup {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GlobalFixup);
        int fromOffset;
        unsigned __int64 toID;
        unsigned __int64 toClassID;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkObjectSerialize);
    static void writeObject(hkDisplaySerializeOStream *, hkReferencedObject *, bool, bool, hkStructureLayout, hkPlatformObjectWriter::Cache *, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    static int writeObject(hkDisplaySerializeOStream *, unsigned char, const void *, const hkClass &, hkPointerMap<const void *, const hkClass *, hkContainerHeapAllocator> &, bool, bool, bool, const hkVtableClassRegistry *, hkPlatformObjectWriter::Cache *, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    static int writeObject(hkDisplaySerializeOStream *, unsigned char, const void *, const hkClass &, bool, bool, bool, const hkVtableClassRegistry *, hkPlatformObjectWriter::Cache *, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    static int writeObject(hkStreamWriter *, const hkStructureLayout &, unsigned __int64, const void *, const hkClass &, hkArray<GlobalFixup, hkContainerHeapAllocator> &, hkPlatformObjectWriter::Cache *, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    static hkReferencedObject *readObject(hkDisplaySerializeIStream *, hkSerializeUtil::ErrorDetails &);
    static unsigned __int64 readObject(hkStreamReader *, void *&, unsigned int &, hkArray<GlobalFixup, hkContainerHeapAllocator> &, unsigned __int64 &);
protected:
    hkObjectSerialize();
};
