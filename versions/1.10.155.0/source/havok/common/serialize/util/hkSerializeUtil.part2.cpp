#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141500800
// hkSerializeUtil::load   hkserializeutil.cpp:415
namespace f4m_141500810 {
template<class T> class hkLocalBuffer {
public:
    explicit hkLocalBuffer(int count) : m_count(count), m_data(hkAllocateStack<T>(count)) {}
    ~hkLocalBuffer() { hkDeallocateStack(m_data, m_count); }
private:
    int m_count;
    T *m_data;
};
class hkResource;
class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const;
};
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    union {
        unsigned m_memSizeAndExternalCount;
        struct { unsigned short m_externalCount, m_memSize; };
    };
    int m_count;
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataObjectImpl : public hkDataRefCounted {};
class hkDataObject {
public:
    hkDataObjectImpl *m_impl;
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
};
class hkDataWorldDict {
public:
    virtual ~hkDataWorldDict();
    hkDataWorldDict(hkMemoryAllocator *);
    virtual hkDataObject getContents() const;
private:
    void *worldState;
    void *m_tracker;
    hkMemoryAllocator *m_allocator;
    char m_typeManager[256];
};
namespace hkDataObjectUtil {
hkResource *toResourceWithRegistry(const hkDataObject &, const hkClassNameRegistry *, unsigned);
}
namespace hkSerializeUtil {
struct ErrorDetails {
    int id;
    hkStringPtr defaultMessage;
    void setErrorIfUnset(int code, const char *message) {
        if (!id) {
            id = code;
            defaultMessage = message;
        }
    }
};
struct LoadOptions {
    int flags;
    bool hasFlag(unsigned bit) const { return (static_cast<unsigned>(flags) >> bit) & 1; }
    const hkClassNameRegistry *m_classNameReg;
    const hkTypeInfoRegistry *m_typeInfoReg;
};
struct FormatDetails {
    int m_formatType, m_formatVersion;
    hkStringPtr m_version;
    unsigned m_layoutRules;
    unsigned short m_maxPredicateId;
    hkArray<unsigned short> m_truePredicates;
};
extern const hkClassNameRegistry *hkSerializeUtil_LoadOptions_getClassNameRegistry(const LoadOptions *);
extern const hkTypeInfoRegistry *hkSerializeUtil_LoadOptions_getTypeInfoRegistry(const LoadOptions *);
void detectFormat(hkStreamReader *, FormatDetails &, ErrorDetails *);
extern hkResource *loadPackfile_f(hkStreamReader *, const FormatDetails &, ErrorDetails *, const hkTypeInfoRegistry *, LoadOptions);
extern hkResult loadXmlTagfileIntoWorld_f(hkStreamReader *, hkDataWorldDict &, ErrorDetails *, const hkClassNameRegistry *);
extern hkResult loadBinaryTagfileIntoWorld_f(hkStreamReader *, hkDataWorldDict &, ErrorDetails *, const hkClassNameRegistry *);

// src: PC_PDB_2019 0x141500810
hkResource *load(hkStreamReader *streamIn, ErrorDetails *errorOut, LoadOptions options) {
    if (!streamIn) {
        if (errorOut) errorOut->setErrorIfUnset(1, "Stream pointer is null");
        return 0;
    }
    if (!streamIn->isOk()) {
        if (errorOut) errorOut->setErrorIfUnset(1, "Stream is not ok");
        return 0;
    }
    const hkClassNameRegistry *classes = hkSerializeUtil_LoadOptions_getClassNameRegistry(&options);
    const hkTypeInfoRegistry *types = hkSerializeUtil_LoadOptions_getTypeInfoRegistry(&options);
    FormatDetails details;
    detectFormat(streamIn, details, errorOut);
    switch (details.m_formatType) {
    case 2:
    case 3:
        return loadPackfile_f(streamIn, details, errorOut, types, options);
    case 4: {
        hkLocalBuffer<char> buffer(16384);
        hkMemoryAllocator &heap = hkMemoryRouter::getInstance().heap();
        hkResource *resource = 0;
        hkDataWorldDict world(&heap);
        if (loadBinaryTagfileIntoWorld_f(streamIn, world, errorOut, classes) == HK_SUCCESS || options.hasFlag(1))
            resource = hkDataObjectUtil::toResourceWithRegistry(world.getContents(), classes, 1);
        return resource;
    }
    case 5: {
        hkLocalBuffer<char> buffer(16384);
        hkMemoryAllocator &heap = hkMemoryRouter::getInstance().heap();
        hkResource *resource = 0;
        hkDataWorldDict world(&heap);
        if (loadXmlTagfileIntoWorld_f(streamIn, world, errorOut, classes) == HK_SUCCESS || options.hasFlag(1))
            resource = hkDataObjectUtil::toResourceWithRegistry(world.getContents(), classes, 1);
        return resource;
    }
    default:
        if (errorOut) errorOut->setErrorIfUnset(2, "Unable to detect format from stream");
        return 0;
    }
}
}
}   // namespace f4m_141500810

// @f4 0x141501fa0
// `anonymous namespace'::checkTagfileWorld   hkserializeutil.cpp:60
namespace f4m_141501fb0 {
class hkClass {
public:
    int getDescribedVersion() const;
};

struct hkDataClass {
    virtual ~hkDataClass();
    virtual void getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
};

struct hkDataWorld {
    virtual ~hkDataWorld();
    virtual void getType() const;
    virtual void getContents() const;
    virtual void getClass() const;
    virtual void getObject() const;
    virtual void findObject() const;
    virtual void findClass() const;
    virtual void createObject() const;
    virtual void removeObject() const;
    virtual void findAllClasses(hkArrayBase<const hkDataClass*>& classesOut) const;
};

struct hkClassNameRegistry {
    virtual ~hkClassNameRegistry();
    virtual void getName() const;
    virtual void registerClass() const;
    virtual void registerList() const;
    virtual void getClasses() const;
    virtual const hkClass* getClassByName(const char* name) const;
};

struct hkVersionPatchManager {
    hkUint64 m_meta[5];
    hkMapBase<hkUint64, hkUint64> m_map;
};

struct hkTagfileError {
    int m_code;
    hkStringPtr m_message;
};

extern "C" {
    hkUint64 hkVersionPatchManager_getUid(const hkVersionPatchManager*, const char*, int);
    extern const char loadVersion0FailedBoilerPlate[];
    extern const char DAT_142dbcb50[];
    extern const char versioningFailedBoilerPlate[];
    extern const char DAT_142dbcb78[];
}

int checkVersionedClasses(
    const hkDataWorld* world,
    hkTagfileError* err,
    const hkVersionPatchManager* patchMgr,
    const hkClassNameRegistry* reg)
{
    hkArray<const hkDataClass*, hkContainerTempAllocator> classes;
    world->findAllClasses(classes);

    for (int i = 0; i < classes.getSize(); ++i) {
        const char* name = classes[i]->getName();
        int version = classes[i]->getVersion();
        const hkClass* klass = reg->getClassByName(name);
        if (!klass || klass->getDescribedVersion() != version) {
            hkUint64 key = hkVersionPatchManager_getUid(patchMgr, name, version);
            if ((int)patchMgr->m_map.getWithDefault(key, ~0ULL) == -1) {
                hkStringBuf buf;
                if (version == 0) {
                    buf.printf(DAT_142dbcb50, name, loadVersion0FailedBoilerPlate);
                } else {
                    buf.printf(DAT_142dbcb78, name, (hkInt64)version, versioningFailedBoilerPlate);
                }
                if (err->m_code == 0) {
                    err->m_code = 4;
                    err->m_message = buf.cString();
                }
                return 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_141501fb0

// @f4 0x1415021a0
// `anonymous namespace'::loadBinaryTagfileIntoWorld   hkserializeutil.cpp:92
namespace f4m_1415021b0 {
class hkStreamReader;
class hkDataWorld;
class hkClassNameRegistry : public hkReferencedObject {};

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl() {}
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkInt32 m_count;

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkBinaryTagfileReader : public hkReferencedObject {
public:
    hkBinaryTagfileReader();
    virtual ~hkBinaryTagfileReader() {}
    virtual hkDataObject load(hkStreamReader* stream, hkDataWorld& world);
};

class hkVersionPatchManager {
public:
    class ClassWrapper : public hkBaseObject {
    public:
        hkUint8 m_pad[8];
    };
    hkResult applyPatches(hkDataWorld& world, ClassWrapper* wrapper) const;
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper {
public:
    hkRefPtr<const hkClassNameRegistry> m_reg;
    hkDefaultClassWrapper(const hkClassNameRegistry* reg);
};

struct hkSerializeErrorDetails {
    int m_id;
    int m_pad;
    hkStringPtr m_defaultMessage;
};

extern const char versioningFailedBoilerPlate[];
extern const hkVersionPatchManager* hkSingleton_s_instance;
extern int checkTagfileWorld_f(hkDataWorld* world, hkSerializeErrorDetails* err, const hkVersionPatchManager* vpm, const hkClassNameRegistry* reg);

hkResult loadBinaryTagfile(hkStreamReader* sr, hkDataWorld& world, hkSerializeErrorDetails* err, const hkClassNameRegistry* reg) {
    hkBinaryTagfileReader reader;
    hkDataObject obj = reader.load(sr, world);
    if (!obj.m_impl) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    if (err && !checkTagfileWorld_f(&world, err, hkSingleton_s_instance, reg)) {
        return HK_FAILURE;
    }

    hkDefaultClassWrapper wrapper(reg);
    hkResult res = hkSingleton_s_instance->applyPatches(world, &wrapper);
    if (res != HK_SUCCESS) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}
}   // namespace f4m_1415021b0

// @f4 0x141502380
// `anonymous namespace'::loadXmlTagfileIntoWorld   hkserializeutil.cpp:128
namespace f4m_141502390 {
class hkStreamReader;
class hkDataWorld;
class hkClassNameRegistry : public hkReferencedObject {};

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl() {}
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkInt32 m_count;

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkXmlTagfileReader : public hkReferencedObject {
public:
    hkXmlTagfileReader() : hkReferencedObject() {}
    virtual ~hkXmlTagfileReader() {}
    virtual hkDataObject load(hkStreamReader* stream, hkDataWorld& world);
};

class hkVersionPatchManager {
public:
    class ClassWrapper : public hkBaseObject {
    public:
        hkUint8 m_pad[8];
    };
    hkResult applyPatches(hkDataWorld& world, ClassWrapper* wrapper) const;
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper {
public:
    hkRefPtr<const hkClassNameRegistry> m_reg;
    hkDefaultClassWrapper(const hkClassNameRegistry* reg);
};

struct hkSerializeErrorDetails {
    int m_id;
    int m_pad;
    hkStringPtr m_defaultMessage;
};

extern const char versioningFailedBoilerPlate[];
extern const hkVersionPatchManager* hkSingleton_s_instance;
extern int checkTagfileWorld_f(hkDataWorld* world, hkSerializeErrorDetails* err, const hkVersionPatchManager* vpm, const hkClassNameRegistry* reg);

hkResult loadXmlTagfile(hkStreamReader* sr, hkDataWorld& world, hkSerializeErrorDetails* err, const hkClassNameRegistry* reg) {
    hkXmlTagfileReader reader;
    hkDataObject obj = reader.load(sr, world);
    if (!obj.m_impl) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    if (err && !checkTagfileWorld_f(&world, err, hkSingleton_s_instance, reg)) {
        return HK_FAILURE;
    }

    hkDefaultClassWrapper wrapper(reg);
    if (hkSingleton_s_instance->applyPatches(world, &wrapper) != HK_SUCCESS) {
        if (err && err->m_id == 0) {
            err->m_id = 4;
            err->m_defaultMessage = versioningFailedBoilerPlate;
        }
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}
}   // namespace f4m_141502390

// @f4 0x141502570
// `anonymous namespace'::loadPackfile   hkserializeutil.cpp:160
namespace f4m_141502580 {
class hkResource;
class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const;
    virtual int read(void*, int);
};
class hkIstream : public hkReferencedObject {
public:
    hkIstream(const void*, int);
    virtual ~hkIstream();
    hkRefPtr<hkStreamReader> m_streamReader;
};
class hkPackfileSectionHeader {
public:
    char m_sectionTag[19], m_nullByte;
    int m_absoluteDataStart, m_localFixupsOffset, m_globalFixupsOffset;
    int m_virtualFixupsOffset, m_exportsOffset, m_importsOffset, m_endOffset;
    int m_pad[4];
};
class hkPackfileHeader {
public:
    int m_magic[2], m_userTag, m_fileVersion;
    unsigned char m_layoutRules[4];
    int m_numSections;
    int m_contentsSectionIndex, m_contentsSectionOffset;
    int m_contentsClassNameSectionIndex, m_contentsClassNameSectionOffset;
    char m_contentsVersion[16];
    int m_flags;
    unsigned short m_maxpredicate, m_predicateArraySizePlusPadding;
    hkPackfileSectionHeader* getSectionHeader(void*, int) const;
};
namespace hkSerializeUtil {
struct FormatDetails {
    int m_formatType, m_formatVersion;
    hkStringPtr m_version;
    unsigned char m_layoutRules[4];
};
struct ErrorDetails {
    int id;
    hkStringPtr defaultMessage;
    void setErrorIfUnset(int code, const char* message) {
        if (!id) { id = code; defaultMessage = message; }
    }
};
struct LoadOptions {
    unsigned flags;
    const hkClassNameRegistry* m_classNameReg;
    const hkTypeInfoRegistry* m_typeInfoReg;
};
}
using namespace hkSerializeUtil;
class hkSerializeDeprecated : public hkReferencedObject {
public:
    virtual bool isEnabled() const;
    virtual hkResult saveXmlPackfile();
    virtual int isLoadable(const FormatDetails&);
    virtual hkResource* loadOldPackfile(hkStreamReader&, const FormatDetails&, ErrorDetails*);
};
extern hkSerializeDeprecated* hkSingleton_s_instance_2;
extern const unsigned char hkStructureLayout_HostLayoutRules[4];
extern const int hkBinaryPackfileWriter_CURRENT_FILE_VERSION;
extern int hkString_memCmp(const void*, const void*, int);
extern const char* hkVersionUtil_getCurrentVersion();
extern const hkTypeInfoRegistry* hkSerializeUtil_LoadOptions_getClassNameRegistry(LoadOptions*);
extern hkBool classSignaturesUpToDate(const void*, const hkTypeInfoRegistry*);
extern hkResource* hkNativePackfileUtils_load(const void*, int, const hkTypeInfoRegistry*);

// src: PC_PDB_2019 0x141502580
hkResource* loadPackfile(hkStreamReader* streamIn, const FormatDetails& details,
                         ErrorDetails* errorOut, const hkTypeInfoRegistry* typeReg,
                         LoadOptions options) {
    hkArray<char, hkContainerTempAllocator> buffer;
    if (details.m_formatType == 2) {
        if (!hkString_memCmp(details.m_layoutRules, hkStructureLayout_HostLayoutRules, 4)) {
            if (details.m_version == hkVersionUtil_getCurrentVersion() && details.m_formatVersion == hkBinaryPackfileWriter_CURRENT_FILE_VERSION) {
                buffer.expandBy(sizeof(hkPackfileHeader));
                streamIn->read(buffer.begin(), sizeof(hkPackfileHeader));
                hkPackfileHeader* header = reinterpret_cast<hkPackfileHeader*>(buffer.begin());
                int numSections = header->m_numSections;
                int sectionSize = numSections * sizeof(hkPackfileSectionHeader);
                int sectionStart = static_cast<int>(reinterpret_cast<char*>(header->getSectionHeader(header, 0)) - buffer.begin());
                if (header->m_fileVersion >= 10) {
                    unsigned short predicateSize = header->m_predicateArraySizePlusPadding;
                    streamIn->read(buffer.expandBy(predicateSize), predicateSize);
                }
                int dataSize = 0;
                buffer.expandBy(sectionSize);
                hkPackfileSectionHeader* sections = reinterpret_cast<hkPackfileSectionHeader*>(buffer.begin() + sectionStart);
                streamIn->read(sections, sectionSize);
                for (int i = 0; i < numSections; ++i) dataSize += sections[i].m_endOffset;
                int dataStart = sectionStart + sectionSize;
                buffer.reserveExactly(buffer.getSize() + dataSize);
                buffer.expandBy(dataSize);
                streamIn->read(buffer.begin() + dataStart, dataSize);
                if (classSignaturesUpToDate(buffer.begin(), hkSerializeUtil_LoadOptions_getClassNameRegistry(&options)))
                    return hkNativePackfileUtils_load(buffer.begin(), buffer.getSize(), typeReg);
                if (options.flags & 1) {
                    if (errorOut) errorOut->setErrorIfUnset(4, "Class signatures not up to date.");
                    return 0;
                }
            }
        } else {
            if (errorOut) errorOut->setErrorIfUnset(3, "Wrong platform for packfile");
            return 0;
        }
        if (buffer.getSize()) {
            hkIstream bufferStream(buffer.begin(), buffer.getSize());
            return hkSingleton_s_instance_2->loadOldPackfile(*bufferStream.m_streamReader, details, errorOut);
        }
    }
    return hkSingleton_s_instance_2->loadOldPackfile(*streamIn, details, errorOut);
}
}   // namespace f4m_141502580

// @f4 0x141502a50
// `anonymous namespace'::loadNewPackfileOnHeap   hkserializeutil.cpp:303
namespace f4m_141502a60 {
class Dummy;
struct hkStringMapOperations {};
template <class Ops, class Allocator> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops);
  ~hkCachedHashMap();
  bool valid(Dummy *it) const {
    hkBool result = isValid(it);
    return result;
  }
  Dummy *getIterator() const;
  Dummy *getNext(Dummy *) const;
  hkBool isValid(Dummy *) const;
  hkUlong getValue(Dummy *) const;
  hkUlong getKey(Dummy *) const;
  void insert(hkUlong, hkUlong);
  hkUlong m_mapState[3];
};
class hkTypeInfoRegistry : public hkReferencedObject {
public:
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
      TypeMap;
  TypeMap m_map;
  int m_finishFlag, m_informMemoryTracker;
  hkTypeInfoRegistry(int finishFlag, int informMemoryTracker)
      : m_map(hkStringMapOperations()), m_finishFlag(finishFlag),
        m_informMemoryTracker(informMemoryTracker) {}
  void merge(const hkTypeInfoRegistry &other) {
    for (Dummy *it = other.m_map.getIterator(); other.m_map.valid(it);
         it = other.m_map.getNext(it))
      m_map.insert(other.m_map.getKey(it), other.m_map.getValue(it));
  }
};
class hkClassNameRegistry : public hkReferencedObject {
public:
  virtual const char *getName() const;
  virtual const hkClass *getClassByName(const char *) const;
};
class hkResource : public hkReferencedObject {
public:
  virtual const char *getName() const;
  virtual void callDestructors();
  struct Import;
  struct Export;
  virtual void getImportsExports(hkArray<Import> &, hkArray<Export> &) const;
  virtual void *getContentsPointer(const char *,
                                   const hkTypeInfoRegistry *) const;
  virtual const char *getContentsTypeName() const;
};
class hkObjectResource : public hkResource {};
class hkDataObjectImpl {
public:
  virtual ~hkDataObjectImpl();
  unsigned short m_externalCount, m_memSize;
  int m_count;
  void removeExternalReference() {
    --m_externalCount;
    if (!--m_count)
      delete this;
  }
};
class hkDataObject {
public:
  hkDataObjectImpl *m_impl;
  hkDataObject(hkDataObjectImpl *impl) : m_impl(impl) {
    if (impl) {
      ++impl->m_externalCount;
      ++impl->m_count;
    }
  }
  ~hkDataObject() {
    if (m_impl) {
      m_impl->removeExternalReference();
    }
  }
};
class hkDataWorldNative {
public:
  hkDataWorldNative(hkBool);
  virtual ~hkDataWorldNative();
  void setClassRegistry(const hkClassNameRegistry *);
  hkDataObjectImpl *wrapObject(void *, const hkClass &) const;
  char m_worldState[360 - sizeof(void *)];
};
namespace hkDataObjectUtil {
hkObjectResource *toObjectWithRegistry(const hkDataObject &,
                                       const hkClassNameRegistry *,
                                       const hkTypeInfoRegistry *, unsigned);
}
class hkStreamReader;
namespace hkSerializeUtil {
struct FormatDetails;
struct ErrorDetails;
struct LoadOptions {
  unsigned flags;
  const hkClassNameRegistry *m_classNameReg;
  const hkTypeInfoRegistry *m_typeInfoReg;
};
} // namespace hkSerializeUtil
extern hkResource *loadPackfile_f(hkStreamReader *,
                                 const hkSerializeUtil::FormatDetails &,
                                 hkSerializeUtil::ErrorDetails *,
                                 const hkTypeInfoRegistry *,
                                 hkSerializeUtil::LoadOptions);
// src: PC_PDB_2019 0x141502a60
hkObjectResource *loadNewPackfileOnHeap(
    hkStreamReader *streamIn, const hkSerializeUtil::FormatDetails &details,
    hkSerializeUtil::ErrorDetails *errorOut,
    const hkClassNameRegistry *classReg, const hkTypeInfoRegistry *typeReg,
    hkSerializeUtil::LoadOptions options) {
  hkTypeInfoRegistry noFinish(0, 1);
  noFinish.merge(*typeReg);
  hkRefPtr<hkResource> resource;
  resource.setAndDontIncrementRefCount(
      loadPackfile_f(streamIn, details, errorOut, &noFinish, options));
  if (resource) {
    hkDataWorldNative world(false);
    world.setClassRegistry(classReg);
    const hkClass *type =
        classReg->getClassByName(resource->getContentsTypeName());
    if (type) {
      hkDataObject contents(
          world.wrapObject(resource->getContentsPointer(0, typeReg), *type));
      return hkDataObjectUtil::toObjectWithRegistry(contents, classReg, typeReg,
                                                    1);
    }
  }
  return 0;
}
}   // namespace f4m_141502a60

// @f4 0x141503820
// hkDefaultClassWrapper::~hkDefaultClassWrapper
namespace f4m_141503830 {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A counted Havok pointer.  src: modding community (hkRefPtr)
template <class T>
struct hkRefPtr {
    ~hkRefPtr() {
        if (pointer) {
            pointer->removeReference();
        }
        pointer = 0;
    }

    T* pointer;
};

struct __declspec(novtable) ShapeHolder : hkBaseObject {
    ~ShapeHolder();

    uint64_t unk08;
    hkRefPtr<hkReferencedObject> shape;
};

ShapeHolder::~ShapeHolder() {
}
}   // namespace f4m_141503830
