#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"

extern hkClass hkClassClass;
namespace hkString { int snprintf(char *, int, const char *, ...); }

void hkPackfileWriter::setContents(const void *object, const hkClass &klass, hkPackfileWriter::AddObjectListener *addListen) {
    setContentsWithRegistry(object, klass, hkSingleton<hkBuiltinTypeRegistry>::getInstance().getVtableClassRegistry(), addListen);
}

void hkPackfileWriter::addImport(const void *object, const char *id) {
    int index = m_knownObjects.getWithDefault(object, -1);
    if (index >= 0)
        m_pendingWrites[index].m_sectionIndex = -2;
    m_knownObjects.insert(object, -2);
    m_imports.insert(object, id);
}

void hkPackfileWriter::addPendingWrite(const void *pointer, const hkClass &klass, const void *pointerIn, const hkClass &klassIn,
    const char *sectionHint) {
    PendingWrite pend;
    pend.m_pointer = pointer;
    pend.m_klass = &klass;
    pend.m_origPointer = pointerIn;
    pend.m_origClass = &klassIn;
    pend.m_sectionIndex = findSectionFor(pointerIn, klassIn, sectionHint);
    pend.m_dataSize = -1;
    m_pendingWrites.pushBack(pend);
    m_numClassInstances += &klass == &hkClassClass;
    m_numDataInstances += &klass != &hkClassClass;
}

void hkPackfileWriter::addSection(const char *apString) {
    sectionTagToIndex(apString);
}

void hkPackfileWriter::setSectionForClass(const hkClass &apArg2, const char *apArg3) {
    m_sectionOverrideByType.insert(apArg2.getName(), sectionTagToIndex(apArg3));
}

void hkPackfileWriter::getCurrentVersion(char *apString, int aiValue) {
    hkString::snprintf(apString, aiValue, "%s", "hk_2014.1.0-r1");
}
