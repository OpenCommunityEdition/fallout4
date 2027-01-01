#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a92050
// hkServerDebugDisplayHandler::hkServerDebugDisplayHandler   hkserverdebugdisplayhandler.cpp:25
namespace f4m_141a92060 {
class hkDisplaySerializeOStream;
class hkDisplaySerializeIStream;

class hkCriticalSection {
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    __forceinline void __cdecl operator delete(void*, hk_size_t) {}

    hkCriticalSection(int spinCount = 0);

    char m_criticalSection[0x28];
};

class hkProcess {
public:
    __forceinline hkProcess() : m_selectable(0) {}
    virtual ~hkProcess() {}

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    char m_pad20[0x10];
};

class hkDebugDisplayHandler {
public:
    __forceinline hkDebugDisplayHandler() {}
    virtual ~hkDebugDisplayHandler() {}
};

class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    struct UnbuiltGeometryInfo {};

    hkServerDebugDisplayHandler(hkDisplaySerializeOStream* outStream, hkDisplaySerializeIStream* inStream);

    hkCriticalSection* m_outstreamLock;
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingRequests;
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingDeparture;
    hkReferencedObject* m_continueData;
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_hashCountMap;
    int m_simpleShapesPerPart;
    int m_simpleShapesPerFrame;
    hkBool m_sendHashes;
};

// src: PC_PDB_2019 0x141a92060
hkServerDebugDisplayHandler::hkServerDebugDisplayHandler(hkDisplaySerializeOStream* outStream, hkDisplaySerializeIStream* inStream)
    : m_continueData(0)
    , m_simpleShapesPerPart(0)
    , m_simpleShapesPerFrame(0)
    , m_sendHashes(0) {
    m_outStream = outStream;
    m_inStream = inStream;
    m_outstreamLock = new hkCriticalSection(1000);
}
}   // namespace f4m_141a92060

// @f4 0x141a93990
// hkServerDebugDisplayHandler::consumeCommand   hkserverdebugdisplayhandler.cpp:712
namespace f4m_141a939a0 {
class hkContainerHeapAllocator;
class hkCriticalSection;
class hkDisplayGeometry;
class hkIArchive;
class hkProcessHandler;

class hkBool
{
public:
    hkBool() : m_bool(false) {}
    hkBool(bool value) : m_bool(value) {}
    hkBool& operator=(bool value) { m_bool = value; return *this; }
    operator bool() const { return m_bool; }
private:
    bool m_bool;
};

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacity;
};

template <typename K, typename V, typename A>
class hkPointerMap
{
public:
    void* m_keys;
    int m_size;
    int m_capacity;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
protected:
    int m_referenceCount;
};

class hkDebugDisplayHandler
{
public:
    virtual void addGeometry();
};

class hkProcess
{
public:
    virtual void consumeCommand(unsigned char command);
protected:
    hkBool m_isOk;
    hkIArchive* m_inputStream;
    hkIArchive* m_outputStream;
    hkProcessHandler* m_processHandler;
    int m_processId;
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();
private:
    void* m_string;
};

class hkIArchive
{
public:
    void readArrayGeneric(void* array, int elementCount, int elementSize);
};

void hkDisplaySerializeIStream_readHash(hkIArchive* archive, unsigned __int64* value);

class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    // src: PC_PDB_2019 0x141a939a0
    virtual void consumeCommand(unsigned char command);
protected:
    void processGeometryWithHashRequested(const unsigned __int64& hash);
    void processGeometryWithHashNotRequested(const unsigned __int64& hash);
private:
    hkCriticalSection* m_outstreamLock;
    hkArray<hkDisplayGeometry*, hkContainerHeapAllocator> m_geometriesAwaitingRequests;
    hkArray<hkDisplayGeometry*, hkContainerHeapAllocator> m_geometriesAwaitingDeparture;
    hkReferencedObject* m_continueData;
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_hashCountMap;
    int m_simpleShapesPerPart;
    int m_simpleShapesPerFrame;
    hkBool m_sendHashes;
};

void hkServerDebugDisplayHandler::consumeCommand(unsigned char command)
{
    switch (command)
    {
    case '2':
        {
            hkStringPtr compilerString;
            unsigned int hash;
            m_inputStream->readArrayGeneric(&hash, 4, 1);
            m_simpleShapesPerPart = hash;
            m_inputStream->readArrayGeneric(&hash, 1, 1);
            m_sendHashes = *((unsigned char*)&hash) != 0;
            m_inputStream->readArrayGeneric(&hash, 4, 1);
            m_simpleShapesPerFrame = hash;
        }
        break;
    case '1':
        {
            unsigned __int64 hash;
            hkDisplaySerializeIStream_readHash(m_inputStream, &hash);
            processGeometryWithHashNotRequested(hash);
        }
        break;
    case '0':
        {
            unsigned __int64 hash;
            hkDisplaySerializeIStream_readHash(m_inputStream, &hash);
            processGeometryWithHashRequested(hash);
        }
        break;
    }
}
}   // namespace f4m_141a939a0

// @f4 0x141a93e80
// hkServerDebugDisplayHandler::addGeometryInParts   hkserverdebugdisplayhandler.cpp:1036
namespace f4m_141a93e90 {
class hkTransformf;

class hkDisplayGeometry : public hkReferencedObject {
public:
    hkUint8 m_pad[0x50];
    int m_type;
    // Wait: m_geometry is at +0x10! Let's check: hkReferencedObject is 0x10 bytes!
};

struct hkDisplayGeometryEx : public hkReferencedObject {
    void* m_geometry; // +0x10
    hkUint8 m_pad[0x48];
    int m_type;       // +0x60
};

class hkDisplayGeometryBuilder {
public:
    virtual ~hkDisplayGeometryBuilder() {}
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual hkBool buildPartialDisplayGeometries(const void* source, int& numGeoms, void* continueData, hkArray<hkDisplayGeometry*>& geoms) const = 0; // +0x28
    virtual void* getInitialContinueData(const void* source) const = 0; // +0x30
};

class hkServerDebugDisplayHandler {
public:
    hkUint8 m_pad[0x88];
    int m_maxGeomsPerPacket;

protected:
    hkResult addGeometryPart(const hkArrayBase<hkDisplayGeometry*>& geoms, const hkTransformf& transform, unsigned long long id, int tag, unsigned long long shapeIdHint, hkBool isLastPart);

public:
    hkResult addGeometryFromBuilder(const void* source, const hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned long long id, int tag, unsigned long long shapeIdHint);
};

hkResult hkServerDebugDisplayHandler::addGeometryFromBuilder(
    const void* source,
    const hkDisplayGeometryBuilder* builder,
    const hkTransformf& transform,
    unsigned long long id,
    int tag,
    unsigned long long shapeIdHint)
{
    void* continueData = builder->getInitialContinueData(source);
    bool ok = true;
    hkArray<hkDisplayGeometry*> geoms;
    hkBool done;
    do {
        int maxGeoms = m_maxGeomsPerPacket;
        done = builder->buildPartialDisplayGeometries(source, maxGeoms, continueData, geoms);
        for (int i = geoms.getSize() - 1; i >= 0; --i) {
            hkDisplayGeometryEx* g = (hkDisplayGeometryEx*)geoms[i];
            if (g->m_type == 6 && g->m_geometry == 0) {
                {
                    char buf[512];
                    hkErrStream os(buf, 512);
                    os << "Unable to build display geometry from source";
                    hkError::messageReport(-1, buf, "hkServerDebugDisplayHandler.cpp", 0x41f);
                }
                geoms.removeAt(i);
            }
        }
        if (geoms.getSize() != 0) {
            ok = (addGeometryPart(geoms, transform, id, tag, shapeIdHint, done) == HK_SUCCESS);
        }
        if (!ok) {
            break;
        }
        hkReferencedObject::removeReferences((const hkReferencedObject* const*)geoms.begin(), geoms.getSize(), sizeof(hkDisplayGeometry*));
        geoms.clear();
    } while (!done);

    hkResult res;
    res.m_enum = ok ? HK_SUCCESS : HK_FAILURE;
    return res;
}
}   // namespace f4m_141a93e90

// @f4 0x141a942f0
// hkServerDebugDisplayHandler::buildAndSendGeometries   hkserverdebugdisplayhandler.cpp:859
namespace f4m_141a94300 {
// Havok 2014.1 hkDisplayGeometryTypes.h
enum hkDisplayGeometryType
{
	HK_DISPLAY_RECTANGLE = 0,
	HK_DISPLAY_SPHERE,
	HK_DISPLAY_BOX,
	HK_DISPLAY_AABB,
	HK_DISPLAY_CONE,
	HK_DISPLAY_SEMICIRCLE,
	HK_DISPLAY_CONVEX,
};

// Havok 2014.1 hkDisplayGeometry.h
class hkGeometry;
class hkDisplayGeometry : public hkReferencedObject
{
	public:

		virtual ~hkDisplayGeometry();

		inline const hkGeometry* getGeometry() const	{ return m_geometry; }
		inline hkDisplayGeometryType getType() const	{ return m_type; }

	protected:

		hkGeometry* m_geometry;
		hkTransform m_transform;
		hkDisplayGeometryType m_type;
};

// Havok 2014.1 hkDisplayGeometryBuilder.h
class hkDisplayGeometryBuilder : public hkReferencedObject
{
	public:

		virtual void buildDisplayGeometries( const hkReferencedObject* source, hkArray<hkDisplayGeometry*>& displayGeometries ) = 0;
		virtual hkBool buildPartialDisplayGeometries( const hkReferencedObject* source, int& numSimpleShapes, hkReferencedObject* continueData, hkArray<hkDisplayGeometry*>& displayGeometries );
		virtual hkReferencedObject* getInitialContinueData( const hkReferencedObject* source );
};

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkProcessHandler;
class hkDebugDisplayHandler;

class hkProcess
{
	public:

		virtual ~hkProcess();
		virtual int getProcessTag() = 0;

		hkBool m_selectable;
		hkDisplaySerializeIStream* m_inStream;
		hkDisplaySerializeOStream* m_outStream;
		hkDebugDisplayHandler* m_displayHandler;
		hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
	public:

		typedef hkUint64 Hash;
		virtual ~hkDebugDisplayHandler();
};

// Report strings of hkServerDebugDisplayHandler.cpp, not in the shared map: the message text and the file name (HK_CURRENT_FILE).
extern "C" const char DAT_142e02dd8[];
extern "C" const char DAT_142e02e08[];

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
	protected:

		mutable class hkCriticalSection* m_outstreamLock;

		void buildAndSendGeometries();
		hkResult useGeometryForHash( const hkArray<hkDisplayGeometry*>& geometries, const Hash& hash, hkBool final );

		struct UnbuiltGeometryInfo
		{
			Hash m_hash;
			const hkReferencedObject* m_source;
			hkDisplayGeometryBuilder* m_builder;
		};

		hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingRequests;
		hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingDeparture;
		hkReferencedObject* m_continueData;
		typedef hkPointerMap<Hash, int> HashCountMap;
		HashCountMap m_hashCountMap;
		int m_simpleShapesPerPart;
		int m_simpleShapesPerFrame;
		hkBool m_sendHashes;
};

// src: PC_PDB_2019 0x141a94300
void hkServerDebugDisplayHandler::buildAndSendGeometries()
{
	int simpleShapesRemaining = m_simpleShapesPerFrame ? m_simpleShapesPerFrame : 1;
	const int numGeometries = m_geometriesAwaitingDeparture.getSize();
	int numSent = 0;

	for ( int i = 0; ( i < numGeometries ) && simpleShapesRemaining; )
	{
		UnbuiltGeometryInfo& info = m_geometriesAwaitingDeparture[i];
		hkInplaceArray<hkDisplayGeometry*, 8> geometries;
		hkBool finished;

		if ( !m_simpleShapesPerFrame && !m_simpleShapesPerPart && !m_continueData )
		{
			info.m_builder->buildDisplayGeometries( info.m_source, geometries );
			finished = true;
		}
		else
		{
			if ( !m_continueData )
			{
				m_continueData = info.m_builder->getInitialContinueData( info.m_source );
			}

			int maxSimpleShapes = 100000000;
			if ( m_simpleShapesPerFrame )
			{
				maxSimpleShapes = hkMath::min2( maxSimpleShapes, simpleShapesRemaining );
			}
			if ( m_simpleShapesPerPart )
			{
				maxSimpleShapes = hkMath::min2( maxSimpleShapes, m_simpleShapesPerPart );
			}

			int numSimpleShapes = maxSimpleShapes;
			finished = info.m_builder->buildPartialDisplayGeometries( info.m_source, numSimpleShapes, m_continueData, geometries );
			if ( m_simpleShapesPerFrame )
			{
				simpleShapesRemaining += numSimpleShapes - maxSimpleShapes;
			}
		}

		for ( int j = geometries.getSize() - 1; j >= 0; --j )
		{
			if ( ( geometries[j]->getType() == HK_DISPLAY_CONVEX ) && ( geometries[j]->getGeometry() == 0 ) )
			{
				{
					char reportBuf[512];
					hkErrStream ostr( reportBuf, sizeof(reportBuf) );
					ostr << DAT_142e02dd8;
					hkError::messageReport( -1, reportBuf, DAT_142e02e08, 925 );
				}
				geometries.removeAt( j );
			}
		}

		if ( finished )
		{
			m_continueData = 0;
			++numSent;
			++i;
			useGeometryForHash( geometries, info.m_hash, true );

			HashCountMap::Iterator it = m_hashCountMap.findKey( info.m_hash );
			const int count = m_hashCountMap.getValue( it ) - 1;
			m_hashCountMap.setValue( it, count );
			if ( count == 0 )
			{
				info.m_builder->removeReference();
				info.m_source->removeReference();
				m_hashCountMap.remove( it );
			}
			else
			{
				m_geometriesAwaitingRequests.expandOne() = info;
			}
		}
		else
		{
			useGeometryForHash( geometries, info.m_hash, false );
		}

		for ( int j = 0; j < geometries.getSize(); ++j )
		{
			delete geometries[j];
		}
	}

	if ( numSent > 0 )
	{
		m_geometriesAwaitingDeparture.removeAtAndCopy( 0, numSent );
	}
}
}   // namespace f4m_141a94300
