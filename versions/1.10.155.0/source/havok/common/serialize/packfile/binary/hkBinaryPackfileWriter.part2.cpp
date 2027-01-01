#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417e0100
// hkBinaryPackfileWriter::fillSectionTags   hkbinarypackfilewriter.cpp:142
namespace f4m_1417e0110 {
void hkString_memSet(void* dst, int c, int n);

struct hkPackfileSectionHeader
{
    hkPackfileSectionHeader()
    {
        hkString_memSet(this, 0, 8);
    }

    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    int m_pad[4];
};

int getArraySizeInBytes(const hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator>& a);

class hkPackfileWriter
{
public:
    struct Options;
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    hkArray<const char*> m_knownSections;
};

class hkBinaryPackfileWriter : public hkPackfileWriter
{
public:
    struct SaveContext
    {
        const hkPackfileWriter::Options& m_options;
        hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator> m_sectionHeaders;
    };

    void fillSectionTags(SaveContext& context);
};

// src: PC_PDB_2019 0x1417e0110
void hkBinaryPackfileWriter::fillSectionTags(hkBinaryPackfileWriter::SaveContext& context)
{
    hkArray<hkPackfileSectionHeader>& headers = context.m_sectionHeaders;
    headers.setSize(m_knownSections.getSize());
    int numBytes = getArraySizeInBytes(headers);
    hkString_memSet(headers.begin(), -1, numBytes);
    for (int i = 0; i < m_knownSections.getSize(); ++i)
    {
        hkString::strNcpy(headers[i].m_sectionTag, *(m_knownSections.begin() + i), 19);
    }
}
}   // namespace f4m_1417e0110

// @f4 0x1417e1550
// hkBinaryPackfileWriter::SaveContext::SaveContext   hkbinarypackfilewriter.cpp:95
namespace f4m_1417e1560 {
// Havok 2014.1 hkStructureLayout.h
class hkStructureLayout
{
public:
	struct LayoutRules
	{
		hkUint8 m_bytesInPointer;
		hkUint8 m_littleEndian;
		hkUint8 m_reusePaddingOptimization;
		hkUint8 m_emptyBaseClassOptimization;
	};

	const LayoutRules& getRules() const { return m_rules; }

protected:
	LayoutRules m_rules;
};

// hkStructureLayout::HostLayoutRules
extern "C" const hkStructureLayout::LayoutRules hkStructureLayout_HostLayoutRules;

// Havok 2014.1 hkObjectCopier.h
class hkObjectCopier : public hkReferencedObject
{
public:
	enum ObjectCopierFlagBits
	{
		FLAG_NONE = 0x0,
		FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
		FLAG_RESPECT_SERIALIZE_IGNORED = 0x2
	};
	typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

// Havok 2014.1 hkObjectWriter.h
class hkObjectWriter : public hkReferencedObject
{
};

// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter : public hkObjectWriter
{
public:
	class Cache;

	hkPlatformObjectWriter(const hkStructureLayout& layout, Cache* cache = nullptr, hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED);

protected:
	hkObjectCopier* m_copier;
	Cache* m_cache;
};

// Havok 2014.1 hkStringMap.h
struct hkStringMapOperations
{
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
	hkCachedHashMap(Operations ops = Operations());

protected:
	struct Elem
	{
		hkUlong hash;
		hkUlong key;
		hkUlong value;
	};

	Elem* m_elem;
	int m_numElems;
	int m_hashMod;
	Operations m_ops;
};

// Havok 2014.1 hkPackfileWriter.h
class hkPackfileWriter : public hkReferencedObject
{
public:
	struct Options
	{
		hkUint32 m_userTag;
		hkStructureLayout m_layout;
		hkBool m_writeMetaInfo;
		hkBool m_writeSerializedFalse;
		const char* m_contentsVersion;
		hkArray<hkUint16> m_truePredicates;
	};
};

// Havok 2014.1 hkBinaryPackfileWriter.h
class hkBinaryPackfileWriter : public hkPackfileWriter
{
private:
	struct SaveContext;
};

// hkBinaryPackfileWriter.cpp (layout reasoned from the constructor)
struct hkBinaryPackfileWriter::SaveContext
{
	SaveContext(const Options& opts);

	const Options& options;
	hkArray<int> sectionStarts;
	hkArray<int> sectionEnds;
	hkStreamWriter* stream;
	hkPlatformObjectWriter writer;
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> classNameToOffset;
	hkArray<int> deferredWrites;
	hkBool byteSwap;
};

// src: PC_PDB_2019 0x1417e1560
hkBinaryPackfileWriter::SaveContext::SaveContext(const Options& opts)
	: options(opts),
	  writer(opts.m_layout, nullptr, hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED),
	  byteSwap(hkStructureLayout_HostLayoutRules.m_littleEndian != opts.m_layout.getRules().m_littleEndian)
{
}
}   // namespace f4m_1417e1560
