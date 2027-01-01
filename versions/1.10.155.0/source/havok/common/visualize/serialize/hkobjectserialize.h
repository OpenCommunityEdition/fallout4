#pragma once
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
template <class T, class U, class V> class hkPointerMap;
template <class T, class U> class hkArray;
template <class T, class U> class hkFlags;
namespace hkSerializeUtil { struct ErrorDetails; }

class hkObjectSerialize {
public:
    struct LocalFixup {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int fromOffset;  // 0x0
        int toOffset;  // 0x4
    };
    struct GlobalFixup {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int fromOffset;  // 0x0
        unsigned __int64 toID;  // 0x8
        unsigned __int64 toClassID;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void writeObject(hkDisplaySerializeOStream *, hkReferencedObject *, bool, bool, hkStructureLayout, hkPlatformObjectWriter::Cache *, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    static int writeObject(hkDisplaySerializeOStream *, unsigned char, const void *, const hkClass &, hkPointerMap<const void *, const hkClass *, hkContainerHeapAllocator> &, bool, bool, bool, const hkVtableClassRegistry *, hkPlatformObjectWriter::Cache *, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    static int writeObject(hkDisplaySerializeOStream *, unsigned char, const void *, const hkClass &, bool, bool, bool, const hkVtableClassRegistry *, hkPlatformObjectWriter::Cache *, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    static int writeObject(hkStreamWriter *, const hkStructureLayout &, unsigned __int64, const void *, const hkClass &, hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator> &, hkPlatformObjectWriter::Cache *, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    static hkReferencedObject * readObject(hkDisplaySerializeIStream *, hkSerializeUtil::ErrorDetails &);
    static unsigned __int64 readObject(hkStreamReader *, void *&, unsigned int &, hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator> &, unsigned __int64 &);
protected:
    hkObjectSerialize();
};
