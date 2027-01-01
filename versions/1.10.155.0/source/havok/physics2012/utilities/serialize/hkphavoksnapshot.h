#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/common/serialize/util/hkstructurelayout.h"

class hkBool;
class hkClass;
class hkReferencedObject;
class hkResource;
class hkStreamReader;
class hkStreamWriter;
class hkpPhysicsData;
class hkpWorld;
struct hkContainerHeapAllocator;

class hkpHavokSnapshot {
public:
    class ConvertListener : public hkPackfileWriter::AddObjectListener {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(ConvertListener);
        virtual ~ConvertListener();
        virtual void addObjectCallback(const void *&, const hkClass *&);
        hkArray<hkReferencedObject *, hkContainerHeapAllocator> m_objects;
    };
    enum SnapshotOptionsBits {
        SNAPSHOT_BINARY_TAGFILE,
        SNAPSHOT_TEXT,
        SNAPSHOT_PACKFILE,
    };
    struct Options : public hkFlags<SnapshotOptionsBits, int> {
        Options(bool b);
        Options(SnapshotOptionsBits b);
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpHavokSnapshot);
    static hkBool save(const void *, const hkClass &, hkStreamWriter *, Options, const hkStructureLayout::LayoutRules *, hkPackfileWriter::AddObjectListener *);
    static hkBool save(const hkpPhysicsData *, hkStreamWriter *, Options, const hkStructureLayout::LayoutRules *);
    static hkBool save(const hkpWorld *, hkStreamWriter *, Options, const hkStructureLayout::LayoutRules *, bool);
    static hkBool saveUnderRootLevel(const void *, const hkClass &, hkStreamWriter *, Options, const hkStructureLayout::LayoutRules *);
    static hkpPhysicsData *load(hkStreamReader *, hkResource **);
};
