#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/serialize/packfile/binary/hkbinarypackfilewriter.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"

extern hkClass hkClassClass;
extern hkClass hkClassMemberClass;
extern hkClass hkClassEnumClass;
extern hkClass hkClassEnumItemClass;

hkBinaryPackfileWriter::hkBinaryPackfileWriter(const hkPackfileWriter::Options &arOptions) : hkPackfileWriter(arOptions) {
    hkPackfileWriter::addSection(SECTION_TAG_CLASSNAMES);
    hkPackfileWriter::setSectionForClass(hkClassClass, hkPackfileWriter::SECTION_TAG_TYPES);
    hkPackfileWriter::setSectionForClass(hkClassMemberClass, hkPackfileWriter::SECTION_TAG_TYPES);
    hkPackfileWriter::setSectionForClass(hkClassEnumClass, hkPackfileWriter::SECTION_TAG_TYPES);
    hkPackfileWriter::setSectionForClass(hkClassEnumItemClass, hkPackfileWriter::SECTION_TAG_TYPES);
}

hkBinaryPackfileWriter::~hkBinaryPackfileWriter() {}
