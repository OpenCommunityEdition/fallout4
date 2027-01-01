#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"
#include "hkAabb16.h"

// @f4 0x141583770
// hkcdSimdTree::aabbCast<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>   hkcdsimdtree.inl:1119
namespace f4m_141583780 {
// Q14: the game's Havok library was built with these switches, which leave the math classes without constructors; kept for the bytes.
// 7272 B with them (exact); without the first 7272 B with 141 bytes differing, without the second 7272 B with 127, without the third 7264 B with 2434.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];       // shape key masks, by the number of bits in use
extern const signed char hkcdSimdTreeUtils_Tables_g_orderingTable[64][4]; // child order, by the outcome of the six comparisons

class hknpBody;
class hknpWorld;
class hkRefCountedProperties;
class hknpCompressedMeshShapeData;
class hknpCollisionQueryDispatcherBase;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpCollisionResult;

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED = 0,
		RAY_CAST = 1,
		SHAPE_CAST = 2,
		POINT_QUERY = 3,
		GET_CLOSEST_POINTS = 4,
		QUERY_AABB = 5
	};
};

// src: PDB 1.10.155
struct hknpShapeType
{
	enum Enum
	{
		CONVEX = 0,
		CONVEX_POLYTOPE = 1,
		SPHERE = 2,
		CAPSULE = 3,
		TRIANGLE = 4,
		COMPRESSED_MESH = 5,
		EXTERN_MESH = 6,
		STATIC_COMPOUND = 7,
		DYNAMIC_COMPOUND = 8,
		HEIGHT_FIELD = 9,
		COMPRESSED_HEIGHT_FIELD = 10,
		SCALED_CONVEX = 11,
		MASKED = 12,
		MASKED_COMPOUND = 13,
		LOD = 14,
		DUMMY = 15,
		USER_0 = 16,
		USER_1 = 17,
		USER_2 = 18,
		USER_3 = 19,
		NUM_SHAPE_TYPES = 20,
		INVALID = 21
	};
};

// src: PDB 1.10.155
struct hknpCollisionDispatchType
{
	enum Enum
	{
		NONE = 0,
		CONVEX = 1,
		COMPOSITE = 2,
		DISTANCE_FIELD = 3,
		USER = 4,
		NUM_TYPES = 5
	};
};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hkRelArray
{
public:
	hkUint16 getSize() const { return m_size; }
	T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
	const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
	void _setSize(int size) { m_size = hkUint16(size); }
	void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

// src: PDB 1.10.155 (class and members)
class hkcdVertex : public hkVector4f
{
public:
	const hkcdVertex& operator=(const hkcdVertex& p) { assign(p); return *this; }
	void assign(const hkVector4f& p) { m_quad = p.m_quad; }
};

// src: PDB 1.10.155 (struct and members)
template <typename STORAGE>
struct hkBitFieldStorage
{
	int getSize() const { return m_numBits; }

	STORAGE m_words;
	int m_numBits;
};

// src: PDB 1.10.155 (class and members)
template <typename STORAGE>
class hkBitFieldBase
{
public:
	int getSize() const { return m_storage.getSize(); }
	int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }

	STORAGE m_storage;
};

// src: PDB 1.10.155 (class)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >
{
};

// src: PDB 1.10.155 (class and members)
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1,
		IS_CONVEX_POLYTOPE_SHAPE = 2,
		IS_COMPOSITE_SHAPE = 4,
		IS_HEIGHT_FIELD_SHAPE = 8,
		USE_SINGLE_POINT_MANIFOLD = 0x10,
		IS_INTERIOR_TRIANGLE = 0x20,
		SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
		USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
		USE_SMALL_FACE_INDICES = 0x100,
		NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
		SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
		IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
		IS_QUAD_SHAPE = 0x1000
	};

	enum ScaleMode
	{
		SCALE_SURFACE = 0,
		SCALE_VERTICES = 1
	};

	hknpShape(hknpCollisionDispatchType::Enum dispatchType) { init(dispatchType); }
	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: the alignment of the shape stands on its first member, as in the shared header, kept for the bytes; 7272 B with it (exact), 7272 B without it with 268 bytes differing
	__declspec(align(16)) hkFlags<FlagsEnum, hkUint16> m_flags;

protected:
	void init(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_dispatchType = dispatchType;
		m_numShapeKeyBits = 0;
		m_userData = 0;
		m_convexRadius = 0.0f;
		m_flags.clear();
	}

public:
	hkUint8 m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
};

// src: PDB 1.10.155 (class and members)
class hknpConvexShape : public hknpShape
{
public:
	virtual ~hknpConvexShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6920 B with plain inline with 6612 bytes differing
	static __forceinline hknpConvexShape* createInPlace(int numVertices, hkReal radius, hkUint8* buffer, int bufferSize, int sizeOfBaseClass)
	{
		hknpConvexShape* convex = new (buffer) hknpConvexShape(numVertices, radius, sizeOfBaseClass);
		convex->setMemorySizeAndFlags(0);
		return convex;
	}

	const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
	hkRelArray<hkcdVertex>& accessVertices() { return m_vertices; }

protected:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7144 B with plain inline with 6826 bytes differing
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		: hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		init(numVertices, radius, sizeOfBaseClass);
	}

	void init(int numVertices, hkReal radius, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(HK_NEXT_MULTIPLE_OF(16, sizeOfBaseClass) - hkGetByteOffsetInt(this, &m_vertices));
		m_vertices._setSize(numVertices);
	}

public:
	hkRelArray<hkcdVertex> m_vertices;
};

// src: PDB 1.10.155 (class and members)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	// src: PDB 1.10.155 (struct and members)
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	virtual ~hknpConvexPolytopeShape();
	virtual hknpShapeType::Enum getType() const;

protected:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7224 B with plain inline with 2056 bytes differing
	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		: hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		init(numVertices, numFaces, numIndices, sizeOfBaseClass);
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7272 B with plain inline with 3298 bytes differing
	__forceinline void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE);
		if (numFaces < 256)
		{
			m_flags.orWith(USE_SMALL_FACE_INDICES);
		}

		const int numPaddedFaces = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const hkUint16 verticesOffset = HK_NEXT_MULTIPLE_OF(16, sizeOfBaseClass);
		const hkUint16 planesOffset = hkUint16(HK_NEXT_MULTIPLE_OF(16, verticesOffset + numVertices * sizeof(hkcdVertex)));
		const hkUint16 facesOffset = hkUint16(HK_NEXT_MULTIPLE_OF(16, planesOffset + numPaddedFaces * sizeof(hkVector4f)));
		const hkUint16 indicesOffset = hkUint16(HK_NEXT_MULTIPLE_OF(16, facesOffset + numFaces * sizeof(Face)));

		m_planes._setOffset(planesOffset - hkGetByteOffsetInt(this, &m_planes));
		m_planes._setSize(numPaddedFaces);
		m_faces._setOffset(facesOffset - hkGetByteOffsetInt(this, &m_faces));
		m_faces._setSize(numFaces);
		m_indices._setOffset(indicesOffset - hkGetByteOffsetInt(this, &m_indices));
		m_indices._setSize(numIndices);
	}

public:
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
};

// src: PDB 1.10.155 (class and members)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6964 B with plain inline with 6510 bytes differing
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
	{
		// Q14: no byte of aabbCast needs __restrict on these locals, but without it this helper is 315 bytes, not the 355 of the game's copy
		hkVector4f* __restrict verts = m_vertices.begin();
		hkVector4f* __restrict planes = m_planes.begin();
		hkVector4f normal;
		hkVector4UtilImpl<hkReal>::setNormalOfTriangle(normal, a, b, c);
		const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
		normal.setXYZ_W(normal, -a.dot<3>(normal));
		normal.mul(invNormalLen);
		verts[0] = a;
		verts[1] = b;
		verts[2] = c;
		verts[3] = d;
		verts[0].setInt24W(0);
		verts[1].setInt24W(1);
		verts[2].setInt24W(2);
		verts[3].setInt24W(3);
		planes[0] = normal;
		planes[1].setNeg<4>(normal);
		planes[2] = normal;
		planes[3] = normal;
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6992 B with plain inline with 5147 bytes differing
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		// Q14: no byte of aabbCast needs __restrict on these locals, but without it this helper is 310 bytes, not the 349 of the game's copy
		hkVector4f* __restrict verts = m_vertices.begin();
		hkVector4f* __restrict planes = m_planes.begin();
		hkVector4f normal;
		hkVector4UtilImpl<hkReal>::setNormalOfTriangle(normal, a, b, c);
		const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
		normal.setXYZ_W(normal, -a.dot<3>(normal));
		normal.mul(invNormalLen);
		verts[0] = a;
		verts[1] = b;
		verts[2] = c;
		verts[3] = a;
		verts[0].setInt24W(0);
		verts[1].setInt24W(1);
		verts[2].setInt24W(2);
		verts[3].setInt24W(0);
		planes[0] = normal;
		planes[1].setNeg<4>(normal);
		planes[2] = normal;
		planes[3] = normal;
	}

	void convertToSingleTriangle()
	{
		hkcdVertex* verts = m_vertices.begin();
		verts[3] = verts[0];
	}
};

// src: PDB 1.10.155 (class and members)
class hknpSphereShape : public hknpConvexShape
{
public:
	virtual ~hknpSphereShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7132 B with plain inline with 5565 bytes differing
	static __forceinline hknpSphereShape* createInPlace(hkVector4fParameter center, hkReal radius, hkUint8* buffer, int bufferSize)
	{
		hknpSphereShape* sphere = new (buffer) hknpSphereShape(center, radius);
		sphere->setMemorySizeAndFlags(0);
		return sphere;
	}

protected:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7132 B with plain inline with 5566 bytes differing
	__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		: hknpConvexShape(4, radius, sizeof(hknpSphereShape))
	{
		init(center);
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7208 B with plain inline with 4539 bytes differing
	__forceinline void init(hkVector4fParameter center)
	{
		m_flags = hkUint16(IS_CONVEX_SHAPE | USE_SINGLE_POINT_MANIFOLD | USE_SMALL_FACE_INDICES);
		// Q14: no byte of aabbCast needs __restrict on this local, but without it this helper is 76 bytes, not the 67 of the game's copy
		hkVector4f* __restrict vertices = m_vertices.begin();
		vertices[0] = center;
		vertices[1] = center;
		vertices[2] = center;
		vertices[3] = center;
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(0);
		vertices[2].setInt24W(0);
		vertices[3].setInt24W(0);
	}
};

// src: PDB 1.10.155 (class and members)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
	virtual ~hknpCapsuleShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7176 B with plain inline with 2054 bytes differing
	static __forceinline hknpCapsuleShape* createInPlace(hkVector4fParameter posA, hkVector4fParameter posB, hkReal radius, hkUint8* buffer, int bufferSize)
	{
		hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(posA, posB, radius);
		capsule->setMemorySizeAndFlags(0);
		return capsule;
	}

protected:
	void init(const hkVector4f& a, const hkVector4f& b);

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7176 B with plain inline with 2046 bytes differing
	__forceinline hknpCapsuleShape(hkVector4fParameter posA, hkVector4fParameter posB, hkReal radius)
		: hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
	{
		init(posA, posB);
	}

public:
	hkVector4f m_a;
	hkVector4f m_b;
};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hknpSparseCompactMap
{
public:
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PDB 1.10.155 (class and members)
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
	hkUint32 m_shapeTagCodecInfo;
};

// src: PDB 1.10.155 (class and members)
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7240 B with plain inline with 4511 bytes differing
	__forceinline hkBool32 isTrianglePartOfQuad(hkUint32 primitiveKey) const
	{
		return m_quadIsFlat.getSize() && m_quadIsFlat.get(primitiveKey >> 1);
	}

	hknpCompressedMeshShapeData* m_data;
	hkBitField m_quadIsFlat;
	hkBitField m_triangleIsInterior;
	int m_numTriangles;
	int m_numConvexShapes;
};

// src: PDB 1.10.155 (struct and members)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
	enum Preset { INVALID = 0xffff, PRESET_DEFAULT = 0 };
	hknpMaterialId(Preset preset) { m_value = (hkUint16)preset; }
	hknpMaterialId() {}
	hknpMaterialId(const hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(handle) {}
};

// src: PDB 1.10.155 (struct and members)
struct hknpQueryFilterData
{
	hknpQueryFilterData()
	{
		m_materialId = hknpMaterialId::invalid();
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyPath
{
	hknpShapeKeyPath() { reset(); }
	void reset() { m_key = 0xffffffff; m_size = 0; }
	void appendSubKey(hkUint32 subkey, int sizeInBits)
	{
		m_key = makeKey(subkey, sizeInBits);
		m_size += sizeInBits;
	}
	hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
	{
		const int size = m_size + sizeInBits;
		hkUint32 maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shiftedSubkey = ((subkey + 1) << (8 * sizeof(hkUint32) - size)) - 1;
		return shiftedSubkey | maskedOldKey;
	}
	hkUint32 getKey() const { return m_key; }

	hkUint32 m_key;
	int m_size;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
	virtual int calcSize() const = 0;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeQueryInfo
{
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7168 B with plain inline with 6690 bytes differing
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* source) { setFromInfo(*source); }

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7164 B with plain inline with 6549 bytes differing
	__forceinline void setFromInfo(const hknpShapeQueryInfo& source)
	{
		m_body = source.m_body;
		m_rootShape = source.m_rootShape;
		m_parentShape = source.m_parentShape;
		m_shapeKeyPath = source.m_shapeKeyPath;
		m_shapeToWorld = source.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = source.m_shapeIsScaled;
		m_shapeScaleMode = source.m_shapeScaleMode;
		m_shapeScale = source.m_shapeScale;
		m_shapeScaleOffset = source.m_shapeScaleOffset;
		m_shapeConvexRadius = source.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<hkReal> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type { TYPE_NULL = 0, TYPE_MATERIAL_PALETTE = 1, TYPE_UFM = 2, TYPE_USER = 3 };

	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* shape, hknpQueryFilterData* filterData) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData) const = 0;

	hkEnum<Type, hkUint8> m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type { TYPE_UNKNOWN = 0, TYPE_CONSTRAINT = 1, TYPE_GROUP = 2, TYPE_PAIR = 3, TYPE_USER = 4 };

	// src: PDB 1.10.155 (struct and members)
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hkUint8 layer) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& filterData, const hknpBody& body) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;

	hkEnum<Type, hkUint8> m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkcdRay m_ray;
	hkPadSpu<hkReal> m_accuracy;
	hkPadSpu<hkReal> m_startTolerance;
	hkPadSpu<hkReal> m_hitTolerance;
	hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155 (class and member)
class hknpCollisionQueryDispatcherBase
{
public:
	void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeUtil
{
	// __restrict in the parameter lists here and below is part of the names of the game's copies of these helpers
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices, hknpShape::ScaleMode mode, hkVector4f* __restrict scale, hkReal* __restrict radius, hkVector4f* __restrict offset);

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7200 B with plain inline with 6817 bytes differing
	static __forceinline void calcScalingParameters(const hknpConvexShape& convexShape, hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut, hkReal* __restrict radiusInOut, hkVector4f* __restrict offsetOut)
	{
		const hkRelArray<hkcdVertex>& vertices = convexShape.getVertices();
		calcScalingParameters(convexShape.getType(), vertices.begin(), vertices.getSize(), mode, scaleInOut, radiusInOut, offsetOut);
	}
};

namespace hkcdStaticTree
{
	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parentAabb, const Codec3Axis& codec, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis4 : public Codec3Axis
	{
		hkBool32 isInternal() const { return m_data & 1; }
		int getData() const { return m_data >> 1; }
		int getDelta() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis5 : public Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename NODE>
	class DynamicStorage
	{
	public:
		const NODE* getNode(int index, bool) const { return &m_nodes[index]; }

		hkArray<NODE, hkContainerHeapAllocator> m_nodes;
	};

	// src: PDB 1.10.155 (class)
	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};

	// src: PDB 1.10.155 (class)
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	// src: PDB 1.10.155 (class and members)
	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		int findLeafByValue(int value) const
		{
			for (int i = 0; i < this->m_nodes.getSize(); ++i)
			{
				if (!this->m_nodes[i].isInternal())
				{
					if (value == this->m_nodes[i].getData())
					{
						return i;
					}
				}
			}
			return -1;
		}
		void getDomain(hkAabb& aabb) const { aabb = m_domain; }

		void getNodeAabb(int node, hkAabb& aabb) const
		{
			hkAabb currentAabb;
			int currentNode = 0;
			getDomain(currentAabb);
			while (currentNode != node)
			{
				hkAabb childAabb;
				const int childrenIndex[2] = { currentNode + 1, currentNode + this->getNode(currentNode, true)->getDelta() };
				Codec3Axis::unpack(currentAabb, *this->getNode(childrenIndex[node >= childrenIndex[1]], true), childAabb);
				currentNode = childrenIndex[node >= childrenIndex[1]];
				currentAabb = childAabb;
			}
			aabb = currentAabb;
		}

		hkAabb m_domain;
	};
}

// src: PDB 1.10.155 (struct and members)
struct hknpCompressedMeshShapeTreeDataRunData
{
	operator hkUint16() const { return m_data; }

	hkUint16 m_data;
};

// The static invBitScalesBuffer of VertexCODEC<hkUint32, 11, 11>::setupParameters and of VertexCODEC<hkUint16, 5, 5>::setupParameters.
// The shared map has no name for them, so each stands under its address.
// Q14: the 16-byte alignment is kept for the bytes; 7272 B with it on both (exact), 7272 B without it with 186 bytes differing.
extern __declspec(align(16)) hkReal DAT_14382ab80[4];
extern __declspec(align(16)) hkReal DAT_14382ab90[4];

// src: PDB 1.10.155 (struct and members)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	enum CompressionMode
	{
		CM_GLOBAL = 0,
		CM_LOCAL_4 = 1,
		CM_LOCAL_2 = 2,
		CM_AUTO = 3
	};

	// src: PDB 1.10.155 (struct and members)
	struct CodecParameters
	{
		CodecParameters() { m_origin.setZero(); m_scale.setZero(); }
		void load(const hkReal data[6])
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(data);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(data + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum { BITS_Z = 8 * sizeof(T) - BITS_X - BITS_Y };

		static void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			const hkReal* invBitScalesBuffer = sizeof(T) == sizeof(hkUint16) ? DAT_14382ab90 : DAT_14382ab80;
			hkVector4f invBitScales = *(hkVector4f*)&invBitScalesBuffer[0];
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(invBitScales);
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6692 B with plain inline with 6257 bytes differing
		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			// Q14: the three masks are 16-byte aligned, kept for the bytes; 7272 B with it (exact), 7336 B without it with 2660 bytes differing
			static __declspec(align(16)) const hkUint32 maskX[4] = { (1 << BITS_X) - 1, 0, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, (1 << BITS_Y) - 1, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, (1 << BITS_Z) - 1, 0 };

			hkVector4f rv;
			if (sizeof(T) == sizeof(hkUint32))
			{
				hkIntVector a; a.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(a); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(a); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(a, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector iv;
				iv.setOr(x, z); iv.setOr(iv, y);
				iv.convertS32ToF32(rv);
			}
			else if (sizeof(T) == sizeof(hkUint64))
			{
				hkIntVector a; a.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector y; y.setShiftRight128<2>(a); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector z; z.setShiftRight32<10>(a); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector x; x.setAnd(a, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector iv;
				iv.setOr(x, z); iv.setOr(iv, y);
				iv.convertS32ToF32(rv);
			}
			else
			{
				hkIntVector iv;
				iv.set(int(vertex & ((1 << BITS_X) - 1)), int((vertex >> BITS_X) & ((1 << BITS_Y) - 1)), int(vertex >> (BITS_X + BITS_Y)), 0);
				iv.convertS32ToF32(rv);
			}
			output.setAddMul(config.m_origin, rv, config.m_scale);
		}
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename VALUE_TYPE>
	struct PrimitiveDataRunBase
	{
		const VALUE_TYPE& getValue() const { return m_value; }
		int getIndex() const { return m_index; }
		int getCount() const { return m_count; }

		VALUE_TYPE m_value;
		hkUint8 m_index;
		hkUint8 m_count;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		// src: PDB 1.10.155 (struct and members)
		struct SharedVertices
		{
			hkUint32 getFirstShared() const { return m_data >> 8; }
			hkUint32 getFirstLocal() const { return m_data & 0xff; }

			hkUint32 m_data;
		};

		// src: PDB 1.10.155 (struct and members)
		struct Primitives
		{
			hkUint32 getFirst() const { return m_data >> 8; }

			hkUint32 m_data;
		};

		// src: PDB 1.10.155 (struct and members)
		struct DataRuns
		{
			hkUint32 getFirst() const { return m_data >> 8; }
			hkUint32 getCount() const { return m_data & 0xff; }

			hkUint32 m_data;
		};

		hkReal m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Primitive
	{
		enum Type
		{
			INVALID = 0,
			TRIANGLE = 1,
			QUAD = 2,
			CUSTOM = 3,
			NUM_TYPES = 4
		};

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7228 B with plain inline with 5538 bytes differing
		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7164 B with plain inline with 5477 bytes differing
		__forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }

		hkUint8 m_indices[4];
	};

	// src: PDB 1.10.155 (struct and members)
	struct ExpandedPrimitiveKey
	{
		ExpandedPrimitiveKey(hkUint32 primitiveKey) { setPrimitiveKey(primitiveKey); }
		void setPrimitiveKey(hkUint32 primitiveKey)
		{
			m_section = primitiveKey >> 8;
			m_primitive = (primitiveKey >> 1) & 0x7f;
			m_triangle = primitiveKey & 1;
		}

		int m_section;
		int m_primitive;
		int m_triangle;
	};

	template <typename T, typename STORAGE>
	static int fetchIndex(int i)
	{
		const int count = sizeof(STORAGE) / sizeof(T);
		return (i & ~(count - 1)) + (count - 1) - (i & (count - 1));
	}

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (struct)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (struct)
template <typename PACKED, typename SHARED, int BITS_PACKED, int BITS_SHARED>
struct hkcdStaticMeshTreeCommonConfig
{
	typedef PACKED PackedVertex;
	typedef SHARED SharedVertex;
	typedef hkcdStaticMeshTreeBase::VertexCODEC<PACKED, BITS_PACKED, BITS_PACKED> PackedVertexCodec;
	typedef hkcdStaticMeshTreeBase::VertexCODEC<SHARED, BITS_SHARED, BITS_SHARED> SharedVertexCodec;
};

// src: PDB 1.10.155 (struct and members)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	typedef typename CONFIG::PackedVertex PackedVertex;
	typedef typename CONFIG::SharedVertex SharedVertex;

	// src: PDB 1.10.155 (struct and members)
	struct Decoder
	{
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6992 B with plain inline with 5559 bytes differing
		__forceinline void setSection(int section, bool requireSectionTree)
		{
			if (section != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != section))
			{
				m_section = &m_mesh->m_sections[section];
				m_nodeSectionIndex = section;
				m_sectionIndex = section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
				m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
				m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
				m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
				m_packedParms.load(m_section->m_codecParms);
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
			}
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6516 B with plain inline with 6121 bytes differing
		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				CONFIG::SharedVertexCodec::decode(m_sharedParms, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				CONFIG::PackedVertexCodec::decode(m_packedParms, m_packedVertices[localIndex], vertexOut);
			}
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6496 B with plain inline with 6121 bytes differing
		__forceinline int decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& primitive = m_primitives[localIndex];
			decodeVertex(primitive.m_indices[0], verticesOut[0]);
			decodeVertex(primitive.m_indices[1], verticesOut[1]);
			decodeVertex(primitive.m_indices[2], verticesOut[2]);
			decodeVertex(primitive.m_indices[3], verticesOut[3]);
			return primitive.m_indices[2] != primitive.m_indices[3] ? 2 : 1;
		}

		const Primitive* getPrimitive(int localIndex) const { return &m_primitives[localIndex]; }
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7200 B with plain inline with 5573 bytes differing
		__forceinline typename Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex)->getType(); }
		hkUint32 getPrimitiveKey(int localIndex, int triangle) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (localIndex << 1) | triangle;
		}

		int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		CompressionMode getCustomPrimitiveCompressionMode(int localIndex) const { return CompressionMode((m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3); }
		int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }

		template <typename T>
		const T& getCustomPrimitiveTag(int localIndex, int tagIndex) const
		{
			return reinterpret_cast<const T&>(m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2 + tagIndex]);
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6292 B with plain inline with 5955 bytes differing
		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i + 1)], verticesOut[i + 1]);
			}
			for (; i < numVertices; ++i)
			{
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i)], verticesOut[i]);
			}
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 5760 B with plain inline with 5421 bytes differing
		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int numVertices = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 firstShared = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
			case CM_GLOBAL:
				decompressCustomPrimitiveVertices<VertexCODEC<hkUint64, 21, 21>, hkUint64>(m_sharedParms, numVertices, m_sharedVertices + firstShared, verticesOut);
				break;
			case CM_LOCAL_4:
				{
					CodecParameters codecParameters;
					VertexCODEC<hkUint32, 11, 11>::setupParameters(aabb, codecParameters);
					decompressCustomPrimitiveVertices<VertexCODEC<hkUint32, 11, 11>, hkUint32>(codecParameters, numVertices, reinterpret_cast<const hkUint32*>(m_sharedVertices + firstShared), verticesOut);
				}
				break;
			case CM_LOCAL_2:
				{
					CodecParameters codecParameters;
					VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, codecParameters);
					decompressCustomPrimitiveVertices<VertexCODEC<hkUint16, 5, 5>, hkUint16>(codecParameters, numVertices, reinterpret_cast<const hkUint16*>(m_sharedVertices + firstShared), verticesOut);
				}
				break;
			default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 0x1f3))
					{
						__debugbreak();
					}
				}
			}
			return numVertices;
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7088 B with plain inline with 6545 bytes differing
		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DATARUN* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRunData* data = 0;
			int searchBounds[2] = { 0, int(m_section->m_dataRuns.getCount()) - 1 };
			for (;;)
			{
				const int count = searchBounds[1] - searchBounds[0] + 1;
				if (count > 4)
				{
					const int midPoint = (searchBounds[0] + searchBounds[1]) >> 1;
					const int delta = localIndex - runs[midPoint].getIndex();
					if (delta >= 0)
					{
						if (delta < runs[midPoint].getCount())
						{
							data = &runs[midPoint].getValue();
							break;
						}
						searchBounds[0] = midPoint + 1;
					}
					else
					{
						searchBounds[1] = midPoint;
					}
				}
				else
				{
					runs += searchBounds[0];
					for (int i = 0; i < count; ++i, ++runs)
					{
						const int delta = localIndex - runs->getIndex();
						if (delta >= 0 && delta < runs->getCount())
						{
							data = &runs->getValue();
							break;
						}
					}
					break;
				}
			}
			return *data;
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7204 B with plain inline with 5878 bytes differing
		__forceinline void getPrimitiveAabb(int localIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(localIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[localIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(localIndex), aabbOut);
			}
		}

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const PackedVertex* m_packedVertices;
		const SharedVertex* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATARUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	// src: PDB 1.10.155 (struct and member)
	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<PackedVertex, hkContainerHeapAllocator> m_packedVertices;
	hkArray<SharedVertex, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PDB 1.10.155 (struct)
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

// src: PDB 1.10.155 (struct and members)
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	enum CustomPrimitiveType
	{
		CUSTOM_PRIMITIVE_SPHERE = 0,
		CUSTOM_PRIMITIVE_CAPSULE = 1,
		CUSTOM_PRIMITIVE_CONVEX = 2,
		NUM_CUSTOM_PRIMITIVE_TYPES = 3
	};

	// src: PDB 1.10.155 (union and members)
	union F32I32
	{
		hkReal m_f32;
		int m_i32;
	};

	static hkReal decode16(const hkInt16& valueI16)
	{
		F32I32 value;
		value.m_i32 = int(valueI16) << 16;
		return value.m_f32;
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7240 B with plain inline with 4511 bytes differing
	static __forceinline hkBool32 isTrianglePartOfQuad(const hknpCompressedMeshShape* shape, hkUint32 primitiveKey)
	{
		return shape->isTrianglePartOfQuad(primitiveKey);
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 4656 B with plain inline with 4474 bytes differing
	__forceinline hknpConvexShape* decodeCustomPrimitive(hknpCompressedMeshShapeTree::Decoder& decoder, int primitiveIndex, hkVector4fParameter scale, hkUint8* buffer, int bufferSize) const
	{
		hkReal convexRadius;
		if (decoder.getCustomPrimitiveNumTags(primitiveIndex))
		{
			convexRadius = decode16(decoder.getCustomPrimitiveTag<hkInt16>(primitiveIndex, 0));
		}
		else
		{
			convexRadius = m_convexRadius;
		}

		hkAabb aabb;
		if (decoder.getCustomPrimitiveCompressionMode(primitiveIndex) == hkcdStaticMeshTreeBase::CM_GLOBAL)
		{
			aabb.setEmpty();
		}
		else
		{
			decoder.getPrimitiveAabb(primitiveIndex, aabb);
		}

		int numVertices = decoder.getCustomPrimitiveNumVertices(primitiveIndex);
		int numVerticesPadded = HK_NEXT_MULTIPLE_OF(4, numVertices);
		const int primitiveType = decoder.getCustomPrimitiveType(primitiveIndex);

		hknpConvexShape* convexShape;
		hkcdVertex vertexBuffer[2];
		hkcdVertex* vertices;
		if (primitiveType == CUSTOM_PRIMITIVE_CONVEX)
		{
			convexShape = hknpConvexShape::createInPlace(numVerticesPadded, convexRadius, buffer, bufferSize, sizeof(hknpConvexShape));
			vertices = convexShape->accessVertices().begin();
		}
		else
		{
			convexShape = 0;
			convexRadius *= scale(0);
			vertices = vertexBuffer;
		}

		decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, vertices, numVertices);

		if (primitiveType == CUSTOM_PRIMITIVE_SPHERE)
		{
			convexShape = hknpSphereShape::createInPlace(vertices[0], convexRadius, buffer, bufferSize);
		}
		else if (primitiveType == CUSTOM_PRIMITIVE_CAPSULE)
		{
			convexShape = hknpCapsuleShape::createInPlace(vertices[0], vertices[1], convexRadius, buffer, bufferSize);
			numVertices = numVerticesPadded = 8;
		}

		vertices = convexShape->accessVertices().begin();
		for (int i = 0; i < numVertices; ++i)
		{
			vertices[i].mul(scale);
			vertices[i].setInt24W(i);
		}
		for (int i = numVertices; i < numVerticesPadded; ++i)
		{
			vertices[i] = vertices[numVertices - 1];
		}
		return convexShape;
	}

	// src: PDB 1.10.155 (struct and members)
	struct KeyMask : public hknpShapeKeyMask
	{
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;
	};

	// src: PDB 1.10.155 (struct and members)
	struct BaseUnaryQuery : public hknpCompressedMeshShapeTree::BaseUnaryQuery
	{
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7248 B with plain inline with 1712 bytes differing
		__forceinline bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hkUint32 key) const
		{
			return !mask || mask->isShapeKeyEnabled(key << m_bitsShift);
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6964 B with plain inline with 5717 bytes differing
		__forceinline int prepareSimdTreeLeaf(hkUint32 key, hkAabb* leafAabb)
		{
			hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(key);
			m_decoder.setSection(expKey.m_section, true);
			if (leafAabb)
			{
				if (m_decoder.getPrimitiveType(expKey.m_primitive) == hkcdStaticMeshTreeBase::Primitive::CUSTOM)
				{
					m_decoder.getPrimitiveAabb(expKey.m_primitive, *leafAabb);
				}
				else
				{
					leafAabb->setEmpty();
				}
			}
			return expKey.m_primitive;
		}

		int m_bitsShift;
		const KeyMask* m_mask;
	};

	// src: PDB 1.10.155 (struct and members)
	struct ShapeCastQueryBase : public BaseUnaryQuery
	{
		hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 1788 B with plain inline with 1726 bytes differing
		__forceinline void processLeaf(const int primitiveIndex)
		{
			hkcdStaticMeshTreeBase::Primitive::Type pType = m_decoder.getPrimitiveType(primitiveIndex);
			if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
			{
				return;
			}

			hkBool32 isTriangleOrQuad = (pType == hkcdStaticMeshTreeBase::Primitive::TRIANGLE || pType == hkcdStaticMeshTreeBase::Primitive::QUAD);

			hknpConvexShape* targetShape;
			hkVector4f vertices[4];
			int numKeys = 1;
			hkUint8 shapeBuffer[2048];

			if (isTriangleOrQuad)
			{
				m_decoder.decodePrimitive(primitiveIndex, vertices);

				hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
				targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				targetTriangleShape->m_convexRadius = m_targetShape->m_convexRadius;
				targetShape = targetTriangleShape;

				if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
				{
					hkUint32 primitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, 0);
					const hknpCompressedMeshShape* cmpShape = static_cast<const hknpCompressedMeshShape*>(m_targetShape);
					if (!isTrianglePartOfQuad(cmpShape, primitiveKey))
					{
						targetTriangleShape->convertToSingleTriangle();
						numKeys = 2;
					}
				}
			}
			else
			{
				const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();
				targetShape = static_cast<const hknpCompressedMeshShapeInternals*>(m_targetShape)->decodeCustomPrimitive(m_decoder, primitiveIndex, scale, shapeBuffer, sizeof(shapeBuffer));
			}

			const hkUint16 targetShapeTag = m_decoder.getPrimitiveData(primitiveIndex);
			for (int i = 0; i < numKeys; ++i)
			{
				hkUint32 primitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, i);
				if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask, primitiveKey))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
					targetTriangleShape->_setVertices(vertices[0], vertices[2], vertices[3]);
					targetTriangleShape->m_convexRadius = m_targetShape->m_convexRadius;
				}

				hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

				hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
				targetChildShapeInfo.m_parentShape = m_targetShape;
				targetChildShapeInfo.m_shapeKeyPath.appendSubKey(primitiveKey, m_decoder.m_mesh->m_bitsPerKey);
				targetChildShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape, targetChildShapeInfo.m_shapeKeyPath.getKey(), targetShape, &targetChildShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput shapeFilterInputA;
						shapeFilterInputA.m_filterData = m_query->m_filterData;
						shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
						shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
						shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
						shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						shapeFilterInputA.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput shapeFilterInputB;
						shapeFilterInputB.m_filterData = targetChildShapeFilterData;
						shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
						shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
						shapeFilterInputB.m_parentShape = m_targetShape;
						shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
						shapeFilterInputB.m_shape = targetShape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					hknpShapeUtil::calcScalingParameters(*targetShape, hknpShape::ScaleMode(hkUint32(targetChildShapeInfo.m_shapeScaleMode)), &targetChildShapeInfo.m_shapeScale, &targetChildShapeInfo.m_shapeConvexRadius.ref(), &targetChildShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetShape, targetChildShapeFilterData, targetChildShapeInfo, m_queryToMesh, m_queryAndTargetSwapped, m_collector, m_startCollector);
			}
		}

		hkTransformf m_queryToMesh;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompositeShape* m_targetShape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startCollector;
	};

	// src: PDB 1.10.155 (struct and members)
	struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
	{
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 1548 B with plain inline with 1485 bytes differing
		__forceinline bool processSimdTreeLeaf(hkUint32 key, const hkcdRay&, hkVector4fParameter halfExtents)
		{
			const int primitiveIndex = prepareSimdTreeLeaf(key, 0);
			processLeaf(primitiveIndex);
			return m_collector->hasHit();
		}
	};
};

// src: PDB 1.10.155 (struct and members)
struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

// src: PDB 1.10.155 (struct and members)
struct hkcdSimdTree : public hkBaseObject
{
	// src: PDB 1.10.155 (struct and members)
	struct Node : public hkcdFourAabb
	{
		template <int INDEX>
		hkUint32 getChildData() const { return m_data[INDEX]; }
		hkUint32 getChildData(int index) const { return m_data[index]; }

		hkUint32 m_data[4];
	};

	// src: PDB 1.10.155 (struct and members)
	struct TransposedPoint
	{
		TransposedPoint(hkVector4fParameter point) { splat(point); }
		void splat(hkVector4fParameter point)
		{
			m_x.setBroadcast<0>(point);
			m_y.setBroadcast<1>(point);
			m_z.setBroadcast<2>(point);
		}

		hkVector4f m_x;
		hkVector4f m_y;
		hkVector4f m_z;
	};

	template <typename QUERY>
	void aabbCast(const hkcdRay& ray, const hkVector4f& halfExtents, QUERY& query, bool stopAtFirstHit, hkUint32 root) const;

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	// src: PDB 1.10.155 (function and parameter names)
	inline int sortVector(hkVector4fParameter xyzw)
	{
		hkVector4f yzwx; yzwx.setPermutation<hkVectorPermutation::YZWX>(xyzw);
		hkVector4f zwxy; zwxy.setPermutation<hkVectorPermutation::ZWXY>(xyzw);
		hkVector4f wxyz; wxyz.setPermutation<hkVectorPermutation::WXYZ>(xyzw);
		const int m0 = xyzw.less(yzwx).getMask() & 7;
		const int m1 = xyzw.less(zwxy).getMask() & 3;
		const int m2 = xyzw.less(wxyz).getMask() & 1;
		return m0 | (m1 << 3) | (m2 << 5);
	}

	// src: PDB 1.10.155 (function and parameter names)
	template <int CHILD_A, int CHILD_B>
	inline hkUint32 sortPushTwo(hkVector4fParameter fractions, hkUint32*& stack, const hkcdSimdTree::Node* node)
	{
		if (fractions(CHILD_A) < fractions(CHILD_B))
		{
			*stack++ = node->getChildData<CHILD_B>();
			return node->getChildData<CHILD_A>();
		}
		else
		{
			*stack++ = node->getChildData<CHILD_A>();
			return node->getChildData<CHILD_B>();
		}
	}

	// src: PDB 1.10.155 (function and parameter names)
	// Q14: forced inline, kept for the carried copy of the sortPush below and not for aabbCast (7272 B, exact, either way); without it that copy is 540 B, the game's is 616 B
	template <int MASK>
	__forceinline hkUint32 sortPush(hkVector4fParameter fractions, hkUint32*& stack, const hkcdSimdTree::Node* node)
	{
		switch (MASK)
		{
		case 1: return node->getChildData<0>();
		case 2: return node->getChildData<1>();
		case 4: return node->getChildData<2>();
		case 8: return node->getChildData<3>();
		case 3: return sortPushTwo<0, 1>(fractions, stack, node);
		case 5: return sortPushTwo<0, 2>(fractions, stack, node);
		case 9: return sortPushTwo<0, 3>(fractions, stack, node);
		case 6: return sortPushTwo<1, 2>(fractions, stack, node);
		case 10: return sortPushTwo<1, 3>(fractions, stack, node);
		case 12: return sortPushTwo<2, 3>(fractions, stack, node);
		default:
			{
				const signed char* order = hkcdSimdTreeUtils_Tables_g_orderingTable[sortVector(fractions)];
				const int count = ((MASK & 1) ? 1 : 0) + ((MASK & 2) ? 1 : 0) + ((MASK & 4) ? 1 : 0) + ((MASK & 8) ? 1 : 0);
				if (count > 3) { *stack++ = node->getChildData(order[3]); }
				if (count > 2) { *stack++ = node->getChildData(order[2]); }
				if (count > 1) { *stack++ = node->getChildData(order[1]); }
				return node->getChildData(order[0]);
			}
		}
	}

	// src: PDB 1.10.155 (function and parameter names)
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6415 B with plain inline with 6195 bytes differing
	__forceinline hkUint32 sortPush(hkVector4fParameter fractions, int mask, hkUint32*& stack, const hkcdSimdTree::Node* node)
	{
		switch (mask)
		{
		case 1: return sortPush<1>(fractions, stack, node);
		case 2: return sortPush<2>(fractions, stack, node);
		case 3: return sortPush<3>(fractions, stack, node);
		case 4: return sortPush<4>(fractions, stack, node);
		case 5: return sortPush<5>(fractions, stack, node);
		case 6: return sortPush<6>(fractions, stack, node);
		case 7: return sortPush<7>(fractions, stack, node);
		case 8: return sortPush<8>(fractions, stack, node);
		case 9: return sortPush<9>(fractions, stack, node);
		case 10: return sortPush<10>(fractions, stack, node);
		case 11: return sortPush<11>(fractions, stack, node);
		case 12: return sortPush<12>(fractions, stack, node);
		case 13: return sortPush<13>(fractions, stack, node);
		case 14: return sortPush<14>(fractions, stack, node);
		default: return sortPush<15>(fractions, stack, node);
		}
	}

	// src: PDB 1.10.155 (function and parameter names)
	inline hkVector4fComparison rayCastFourAabbs(const hkcdRay& ray, const hkcdSimdTree::TransposedPoint& orgT, const hkcdSimdTree::TransposedPoint& invDirT, hkVector4fParameter fractionsIn, const hkcdFourAabb* node, hkVector4f* __restrict fractionsOut)
	{
		hkVector4f lx; lx.setSub(node->m_lx, orgT.m_x);
		hkVector4f hx; hx.setSub(node->m_hx, orgT.m_x);
		hkVector4f nearXt; nearXt.setMul(lx, invDirT.m_x);
		hkVector4f farXt; farXt.setMul(hx, invDirT.m_x);

		hkVector4f ly; ly.setSub(node->m_ly, orgT.m_y);
		hkVector4f hy; hy.setSub(node->m_hy, orgT.m_y);
		hkVector4f nearYt; nearYt.setMul(ly, invDirT.m_y);
		hkVector4f farYt; farYt.setMul(hy, invDirT.m_y);

		hkVector4f lz; lz.setSub(node->m_lz, orgT.m_z);
		hkVector4f hz; hz.setSub(node->m_hz, orgT.m_z);
		hkVector4f nearZt; nearZt.setMul(lz, invDirT.m_z);
		hkVector4f farZt; farZt.setMul(hz, invDirT.m_z);

		hkVector4f nearX; nearX.setMin(nearXt, farXt);
		hkVector4f farX; farX.setMax(nearXt, farXt);

		hkVector4f nearY; nearY.setMin(nearYt, farYt);
		hkVector4f farY; farY.setMax(nearYt, farYt);

		hkVector4f nearZ; nearZ.setMin(nearZt, farZt);
		hkVector4f farZ; farZ.setMax(nearZt, farZt);

		hkVector4f nearMax; nearMax.setMax(nearX, nearY); nearMax.setMax(nearMax, nearZ); nearMax.setMax(nearMax, hkVector4f::getZero());
		hkVector4f farMin; farMin.setMin(farX, farY); farMin.setMin(farMin, farZ); farMin.setMin(farMin, fractionsIn);

		hkVector4fComparison hit = nearMax.lessEqual(farMin);
		hkVector4fComparison valid = node->m_lx.lessEqual(node->m_hx);
		hit.setAnd(hit, valid);
		*fractionsOut = nearMax;
		return hit;
	}
}

// src: PC_PDB_2019 0x141583780
template <>
void hkcdSimdTree::aabbCast<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>(
	const hkcdRay& ray, const hkVector4f& halfExtents, hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled& query, bool stopAtFirstHit, hkUint32 root) const
{
	const hkVector4f invalids = hkVector4f::getConstant<HK_QUADREAL_MAX>();
	TransposedPoint halfExtentsT(halfExtents);
	TransposedPoint orgT(ray.m_origin);
	TransposedPoint invDirT(ray.m_invDirection);

	hkUint32 buffer[256];
	buffer[255] = 0xcf213844;
	hkUint32* stack = buffer;
	*stack++ = root << 1;

	hkVector4f maxFractions;
	maxFractions.setAll(query.getFraction());

	do
	{
		hkUint32 nodeData = *--stack;
		for (;;)
		{
			if (0 == (nodeData & 1))
			{
				const Node* node = &m_nodes[nodeData >> 1];

				hkcdFourAabb sum;
				sum.m_lx.setSub(node->m_lx, halfExtentsT.m_x);
				sum.m_hx.setAdd(node->m_hx, halfExtentsT.m_x);
				sum.m_ly.setSub(node->m_ly, halfExtentsT.m_y);
				sum.m_hy.setAdd(node->m_hy, halfExtentsT.m_y);
				sum.m_lz.setSub(node->m_lz, halfExtentsT.m_z);
				sum.m_hz.setAdd(node->m_hz, halfExtentsT.m_z);

				hkVector4f hitFractions;
				hkVector4fComparison hit = hkcdSimdTreeUtils::rayCastFourAabbs(ray, orgT, invDirT, maxFractions, &sum, &hitFractions);
				if (hit.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>())
				{
					hitFractions.setSelect(hit, hitFractions, invalids);
					nodeData = hkcdSimdTreeUtils::sortPush(hitFractions, hit.getMask(), stack, node);
					continue;
				}
				break;
			}
			else
			{
				query.processSimdTreeLeaf(nodeData >> 1, ray, halfExtents);
				hkVector4f newFractions;
				newFractions.setAll(query.getFraction());
				if (stopAtFirstHit && newFractions.less(maxFractions).anyIsSet())
				{
					return;
				}
				maxFractions = newFractions;
				break;
			}
		}
	}
	while (stack != buffer);

	if (buffer[255] != 0xcf213844)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Stack overflow";
		if (hkError::messageError(0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x493))
		{
			__debugbreak();
		}
	}
}
}   // namespace f4m_141583780

// @f4 0x141597f60
// hkcdSimdTree::closestFromAabb<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>   hkcdsimdtree.inl:1405
namespace f4m_141597f70 {
// src: PC_PDB_2019 0x141597f70

extern "C" { extern const signed char hkcdSimdTreeUtils_Tables_g_orderingTable[64][4]; }

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
	enum
	{
		UNARY_STACK_SIZE = 256
	};

	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }

		__forceinline hkUint32 getChildData(int i) const { return m_data[i]; }
	};

	struct TransposedAabb : hkcdFourAabb
	{
		__forceinline TransposedAabb() {}
		__forceinline TransposedAabb(const hkAabb& aabb)
		{
			splat(aabb);
		}

		__forceinline void splat(const hkAabb& aabb)
		{
			m_lx.setBroadcast<0>(aabb.m_min);
			m_ly.setBroadcast<1>(aabb.m_min);
			m_lz.setBroadcast<2>(aabb.m_min);
			m_hx.setBroadcast<0>(aabb.m_max);
			m_hy.setBroadcast<1>(aabb.m_max);
			m_hz.setBroadcast<2>(aabb.m_max);
		}
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;

	template <typename QUERY>
	void closestFromAabb(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, QUERY& query, unsigned int root) const;
};

namespace hkcdSimdTreeUtils
{
	__forceinline int sortVector(const hkVector4f& v)
	{
		hkVector4f yzwx; yzwx.setPermutation<hkVectorPermutation::YZWX>(v);
		hkVector4f zwxy; zwxy.setPermutation<hkVectorPermutation::ZWXY>(v);
		hkVector4f wxyz; wxyz.setPermutation<hkVectorPermutation::WXYZ>(v);
		const int m0 = v.less(yzwx).getMask() & 7;
		const int m1 = v.less(zwxy).getMask() & 3;
		const int m2 = v.less(wxyz).getMask() & 1;
		return m0 | (m1 << 3) | (m2 << 5);
	}

	template <int A, int B>
	__forceinline unsigned int sortPushTwo(const hkVector4f& values, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		if (values(A) < values(B))
		{
			*stack++ = node->getChildData<B>();
			return node->getChildData<A>();
		}
		else
		{
			*stack++ = node->getChildData<A>();
			return node->getChildData<B>();
		}
	}

	template <int MASK>
	__forceinline unsigned int sortPushT(const hkVector4f& values, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		switch (MASK)
		{
		case 1: return node->getChildData<0>();
		case 2: return node->getChildData<1>();
		case 4: return node->getChildData<2>();
		case 8: return node->getChildData<3>();
		case 3: return sortPushTwo<0, 1>(values, stack, node);
		case 5: return sortPushTwo<0, 2>(values, stack, node);
		case 9: return sortPushTwo<0, 3>(values, stack, node);
		case 6: return sortPushTwo<1, 2>(values, stack, node);
		case 10: return sortPushTwo<1, 3>(values, stack, node);
		case 12: return sortPushTwo<2, 3>(values, stack, node);
		default:
			{
				const int order = sortVector(values);
				const signed char* indices = hkcdSimdTreeUtils_Tables_g_orderingTable[order];
				const int count = ((MASK & 1) ? 1 : 0) + ((MASK & 2) ? 1 : 0) + ((MASK & 4) ? 1 : 0) + ((MASK & 8) ? 1 : 0);
				if (count > 3) { *stack++ = node->getChildData(indices[3]); }
				if (count > 2) { *stack++ = node->getChildData(indices[2]); }
				if (count > 1) { *stack++ = node->getChildData(indices[1]); }
				return node->getChildData(indices[0]);
			}
		}
	}

	__forceinline unsigned int sortPush(const hkVector4f& values, int mask, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		switch (mask)
		{
		case 1: return sortPushT<1>(values, stack, node);
		case 2: return sortPushT<2>(values, stack, node);
		case 3: return sortPushT<3>(values, stack, node);
		case 4: return sortPushT<4>(values, stack, node);
		case 5: return sortPushT<5>(values, stack, node);
		case 6: return sortPushT<6>(values, stack, node);
		case 7: return sortPushT<7>(values, stack, node);
		case 8: return sortPushT<8>(values, stack, node);
		case 9: return sortPushT<9>(values, stack, node);
		case 10: return sortPushT<10>(values, stack, node);
		case 11: return sortPushT<11>(values, stack, node);
		case 12: return sortPushT<12>(values, stack, node);
		case 13: return sortPushT<13>(values, stack, node);
		case 14: return sortPushT<14>(values, stack, node);
		default: return sortPushT<15>(values, stack, node);
		}
	}
}

struct hkcdStaticMeshTreeBase_Section
{
	unsigned char _pad0[0x30];
	hkReal m_codecParms[6];           // +0x30 (offset[3], scale[3])
	hkUint32 m_firstPackedVertex;     // +0x48
	hkUint32 m_sharedVerticesData;    // +0x4c: low 8 = numPackedVertices, high 24 = sharedVerticesIndex offset
	hkUint32 m_primitivesData;        // +0x50: high 24 = primitives offset
	hkUint32 m_dataRunsData;          // +0x54: high 24 = dataRuns offset
	hkUint32 m_unused58;              // +0x58
	hkUint8 m_page;                   // +0x5c
	hkUint8 _pad5d[3];                // +0x5d..0x5f (sizeof == 0x60)
};

struct hkcdStaticMeshTreeBase_Tree
{
	unsigned char _pad0[0x40];
	hkArray<hkcdStaticMeshTreeBase_Section, hkContainerHeapAllocator> m_sections;      // +0x40
	hkArray<hkUint32, hkContainerHeapAllocator> m_primitives;                          // +0x50
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;                 // +0x60
	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;                      // +0x70
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;                      // +0x80
	hkArray<hkUint32, hkContainerHeapAllocator> m_dataRuns;                            // +0x90
};

struct hknpCollisionQueryCollector_Min
{
	unsigned char _pad0[0x10];
	hkSimdFloat32 m_earlyOutThreshold; // +0x10
};

namespace hknpCompressedMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryBase
	{
		unsigned char _pad0[0x20];
		hkVector4f m_offset;                                  // +0x20
		hkVector4f m_scale;                                   // +0x30
		const hkcdStaticMeshTreeBase_Tree* m_tree;            // +0x40
		const hkcdStaticMeshTreeBase_Section* m_section;      // +0x48
		const hkUint32* m_primitives;                         // +0x50
		const hkUint32* m_packedVertices;                     // +0x58
		const hkUint64* m_sharedVertices;                     // +0x60
		const hkUint16* m_sharedVerticesIndex;                // +0x68
		const hkUint32* m_dataRuns;                           // +0x70
		hkUint32 m_numPackedVertices;                         // +0x78
		int m_sectionIdx;                                     // +0x7c
		int m_cachedSectionIdx;                               // +0x80
		unsigned char _pad84[0x128 - 0x84];
		hknpCollisionQueryCollector_Min* m_collector;         // +0x128

		unsigned int processLeaf(int primIdx);

		__forceinline void setSection(int sectionIdx)
		{
			if (sectionIdx != m_sectionIdx || m_cachedSectionIdx != sectionIdx)
			{
				const hkcdStaticMeshTreeBase_Tree* tree = m_tree;
				m_section = &tree->m_sections[sectionIdx];
				m_cachedSectionIdx = sectionIdx;
				m_sectionIdx = sectionIdx;
				const hkcdStaticMeshTreeBase_Section* section = m_section;
				m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
				m_sharedVertices = &tree->m_sharedVertices[(int)((unsigned int)section->m_page << 16)];
				m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + ((hk_size_t)section->m_sharedVerticesData >> 8);
				m_dataRuns = tree->m_dataRuns.begin() + ((hk_size_t)section->m_dataRunsData >> 8);
				m_numPackedVertices = section->m_sharedVerticesData & 0xff;
				m_primitives = tree->m_primitives.begin() + ((hk_size_t)section->m_primitivesData >> 8);
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - (hk_size_t)(m_section->m_sharedVerticesData & 0xff);
			}
		}
	};

	struct GetClosestPointsToConvexQueryUnscaled : GetClosestPointsToConvexQueryBase
	{
		__forceinline unsigned int processLeaf(int leafKey, hkSimdFloat32& maxDistanceSquared)
		{
			int sectionIdx = (int)((unsigned int)leafKey >> 8);
			int primIdx = ((unsigned int)leafKey >> 1) & 0x7f;
			setSection(sectionIdx);
			unsigned int ret = GetClosestPointsToConvexQueryBase::processLeaf(primIdx);
			hkSimdFloat32 d;
			d.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistanceSquared = d * d;
			return ret;
		}
	};
}

template <>
void hkcdSimdTree::closestFromAabb<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>(
	const hkAabb& aabb,
	const hkSimdFloat32& maxDistanceSquared,
	hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled& query,
	unsigned int root) const
{
	TransposedAabb aabbT(aabb);
	hkVector4f maxDist2;
	maxDist2.setAll(maxDistanceSquared);
	hkUint32 stack[UNARY_STACK_SIZE];
	stack[UNARY_STACK_SIZE - 1] = 0xcf213844u;
	hkUint32* top = stack;
	*top++ = root << 1;
	const hkVector4f zero = hkVector4f::getZero();
	do
	{
		hkUint32 cur = *--top;
		for (;;)
		{
			if (false == (cur & 1))
			{
				const Node& node = m_nodes[cur >> 1];
				hkVector4f dx, dy, dz;
				dx.setSub(aabbT.m_lx, node.m_hx); dx.setMax(zero, dx);
				hkVector4f dx1; dx1.setSub(aabbT.m_hx, node.m_lx); dx.setMin(dx, dx1);
				dy.setSub(aabbT.m_ly, node.m_hy); dy.setMax(zero, dy);
				hkVector4f dy1; dy1.setSub(aabbT.m_hy, node.m_ly); dy.setMin(dy, dy1);
				dz.setSub(aabbT.m_lz, node.m_hz); dz.setMax(zero, dz);
				hkVector4f dz1; dz1.setSub(aabbT.m_hz, node.m_lz); dz.setMin(dz, dz1);
				hkVector4f dist2; dist2.setMul(dx, dx); dist2.addMul(dy, dy); dist2.addMul(dz, dz);
				hkVector4fComparison valid = node.m_lx.lessEqual(node.m_hx);
				hkVector4fComparison hit; hit.setAnd(valid, dist2.lessEqual(maxDist2));
				const int mask = hit.getMask();
				if (mask)
				{
					cur = hkcdSimdTreeUtils::sortPush(dist2, mask, top, &node);
					continue;
				}
				break;
			}
			else
			{
				hkSimdFloat32 d = maxDist2.getComponent<0>();
				query.processLeaf((int)(cur >> 1), d);
				maxDist2.setAll(d);
				break;
			}
		}
	}
	while (top != stack);

	if (stack[UNARY_STACK_SIZE - 1] != 0xcf213844u)
	{
		do
		{
			char assertBuf[0x200];
			hkErrStream ostr(assertBuf, 0x200);
			ostr << "Stack overflow";
			if (hkError::messageError((int)0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x5a9))
			{
				__debugbreak();
			}
		} while (0);
	}
}
}   // namespace f4m_141597f70

// @f4 0x1415e0be0
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::convertToGeometry   hkcdstaticmeshtree.inl:1273
namespace f4m_1415e0bf0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry : hkReferencedObject {
    struct Triangle {
        int m_a, m_b, m_c, m_material;
        void set(int a, int b, int c, int material) {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    void clear();
};
class hkGeometryUtils {
  public:
    static void weldVertices(hkGeometry &meshGeometry, float threshold);
};
extern const char DAT_142dbe0b0[], DAT_142dbe5c0[];
extern const __m128i DAT_142dbe6d0;
extern const __m128i DAT_142dbe6c0;
extern const __m128i DAT_142dbe6b0;
extern const __m128i DAT_142dbe6a0;
extern const __m128i DAT_142dbe690;
extern const __m128i DAT_142dbe680;

extern const hkVector4f DAT_14382ab70;
namespace hkcdStaticTree {
struct Codec3Axis4;
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
        void setDomain(const hkAabb &domain) {
            scale.setSub(domain.m_max, domain.m_min);
            offset.load<4, HK_IO_SIMD_ALIGNED>(&domain.m_min(0));
            scale.mul(DAT_14382ab70);
        }
        void load(const float *p) {
            offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
            scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
            scale.zeroComponent<3>();
        }
    };
    struct Primitive {
        enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
        unsigned char m_indices[4];
        Type getType() const {
            const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
            if (d == c) {
                if (c == b)
                    return CUSTOM;
                return TRIANGLE;
            }
            if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
                return INVALID;
            return QUAD;
        }
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
        } m_dataRuns;
        unsigned char m_numPackedVertices, m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page, m_flags, m_layerData, m_unusedData;
    };
    int m_numPrimitiveKeys, m_bitsPerKey;
    unsigned m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<unsigned short> m_sharedVerticesIndex;
};

template <class Packed, class Shared, int PackedBits, int SharedBits> struct hkcdStaticMeshTreeCommonConfig {
};
struct hknpCompressedMeshShapeTreeDataRunData {
    hkUint16 m_data;
};
struct hknpCompressedMeshShapeTreeDataRun {
    hknpCompressedMeshShapeTreeDataRunData m_value;
    hkUint8 m_index, m_count;
};

template <class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
    hkArray<unsigned> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;

    struct Decoder {
        CodecParameters m_sharedParms, m_packedParms;
        const hkcdStaticMeshTree *m_mesh;
        const Section *m_section;
        const Primitive *m_primitives;
        const unsigned *m_packedVertices;
        const hkUint64 *m_sharedVertices;
        const unsigned short *m_sharedVerticesIndex;
        const DataRun *m_primitiveDataRuns;
        int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

        __forceinline void initialize(const hkcdStaticMeshTree *mesh) {
            m_sharedParms.offset.setZero();
            m_sharedParms.scale.setZero();
            m_packedParms.offset.setZero();
            m_packedParms.scale.setZero();
            m_mesh = mesh;
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            m_sectionIndex = m_nodeSectionIndex = -1;
            m_sharedParms.setDomain(m_mesh->m_domain);
        }
        __forceinline void setSection(int index) {
            if (index == m_sectionIndex && index == m_nodeSectionIndex)
                return;
            m_section = &m_mesh->m_sections[index];
            m_nodeSectionIndex = index;
            m_sectionIndex = index;
            m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
            m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
            m_sharedVerticesIndex =
                m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
            m_primitiveDataRuns =
                m_mesh->m_primitiveDataRuns.begin() + (hkUlong(m_section->m_dataRuns.m_data) >> 8);
            m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
            m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
            m_packedParms.load(m_section->m_codecParms);
            m_sharedVerticesIndex -= int(m_section->m_sharedVertices.m_data & 255);
        }
        unsigned getPrimitiveKey(int primitive, int triangle) const {
            return (unsigned(m_sectionIndex) << 8) | (primitive << 1) | triangle;
        }
        __forceinline void decodeVertex(int index, hkVector4f &out) const {
            if (index >= m_firstSharedIndex) {
                const __m128i bits = _mm_castpd_si128(_mm_load_sd(
                    reinterpret_cast<const double *>(m_sharedVertices + m_sharedVerticesIndex[index])));
                __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 10), 0x55), DAT_142dbe6a0);
                __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(bits, 2), 5), DAT_142dbe690);
                __m128i x = _mm_and_si128(bits, DAT_142dbe680);
                out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)),
                                                   m_sharedParms.scale.m_quad),
                                        m_sharedParms.offset.m_quad);
            } else {
                const __m128i bits =
                    _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(m_packedVertices + index)));
                __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 22), 0), DAT_142dbe6d0);
                __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 11), 0), DAT_142dbe6c0);
                __m128i x = _mm_and_si128(bits, DAT_142dbe6b0);
                out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)),
                                                   m_packedParms.scale.m_quad),
                                        m_packedParms.offset.m_quad);
            }
        }
        __forceinline int decodePrimitive(int index, hkVector4f *vertices) const {
            const Primitive &primitive = m_primitives[index];
            decodeVertex(primitive.m_indices[0], vertices[0]);
            decodeVertex(primitive.m_indices[1], vertices[1]);
            decodeVertex(primitive.m_indices[2], vertices[2]);
            decodeVertex(primitive.m_indices[3], vertices[3]);
            return 1 + (primitive.m_indices[2] != primitive.m_indices[3]);
        }
    };
    struct CustomGeometryConverter {
        virtual ~CustomGeometryConverter();
        virtual bool isPrimitiveEnabled(unsigned key) const;
        virtual void appendCustomPrimitiveToGeometry(const Decoder &decoder, int primitiveIndex,
                                                     hkGeometry &geometry) const;
    };
    enum TriangleMaterial { PRIMITIVE_DATA, PRIMITIVE_KEY };
    void convertToGeometry(int sectionIndex, hkGeometry &geometry, const CustomGeometryConverter &gc,
                           bool append, bool weld, TriangleMaterial tm) const;
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun>
    MeshTree;

static __forceinline const hknpCompressedMeshShapeTreeDataRun *
getPrimitiveData(const MeshTree::Decoder &decoder, int primitiveIndex) {
    const hknpCompressedMeshShapeTreeDataRun *runs = decoder.m_primitiveDataRuns;
    const hknpCompressedMeshShapeTreeDataRun *run = 0;
    int first = 0;
    int last = int(decoder.m_section->m_dataRuns.m_data & 255) - 1;
    int count = last - first + 1;
    while (count > 4) {
        const int middle = (last + first) >> 1;
        const int offset = primitiveIndex - runs[middle].m_index;
        if (offset >= 0) {
            if (offset < runs[middle].m_count) {
                run = &runs[middle];
                return run;
            }
            first = middle + 1;
        } else {
            last = middle;
        }
        count = last - first + 1;
    }
    {
        const hknpCompressedMeshShapeTreeDataRun *current = runs + first;
        for (int i = 0; i < count; ++i, ++current) {
            const int offset = primitiveIndex - current->m_index;
            if (offset >= 0 && offset < current->m_count) {
                run = current;
                break;
            }
        }
    }
    return run;
}

// src: PC_PDB_2019 0x1415e0bf0
template <> void MeshTree::convertToGeometry(int sectionIndex, hkGeometry &geometry,
                                             const CustomGeometryConverter &gc, bool append, bool weld,
                                             TriangleMaterial tm) const {
    if (!append)
        geometry.clear();

    Decoder decoder;
    decoder.initialize(this);
    decoder.setSection(sectionIndex);
    const int numPrimitives = decoder.m_section->m_primitives.m_data & 255;
    for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex) {
        const Primitive::Type type = decoder.m_primitives[primitiveIndex].getType();
        if (type == Primitive::CUSTOM) {
            if (gc.isPrimitiveEnabled((unsigned(decoder.m_sectionIndex) << 8) | (primitiveIndex << 1)))
                gc.appendCustomPrimitiveToGeometry(decoder, primitiveIndex, geometry);
        } else if (type != Primitive::INVALID) {
            hkVector4f vertices[4];
            const int material = getPrimitiveData(decoder, primitiveIndex)->m_value.m_data;
            const int numTriangles = decoder.decodePrimitive(primitiveIndex, vertices);
            const int baseIndex = geometry.m_vertices.getSize();
            bool addVertices = false;
            for (int i = 0; i < numTriangles; ++i) {
                const unsigned key = decoder.getPrimitiveKey(primitiveIndex, i);
                if (gc.isPrimitiveEnabled(key)) {
                    int materialValue = 0;
                    switch (tm) {
                    case PRIMITIVE_DATA:
                        materialValue = material;
                        break;
                    case PRIMITIVE_KEY:
                        materialValue = key;
                        break;
                    default: {
                        char assertBuf[512];
                        hkErrStream ostr(assertBuf, sizeof(assertBuf));
                        ostr << DAT_142dbe5c0;
                        if (hkError::messageError(0xde9101f6, assertBuf, DAT_142dbe0b0, 1303))
                            __debugbreak();
                        break;
                    }
                    }
                    geometry.m_triangles.expandOne().set(baseIndex, baseIndex + 1 + i, baseIndex + 2 + i,
                                                         materialValue);
                    addVertices = true;
                }
            }
            if (addVertices)
                geometry.m_vertices.append(vertices, numTriangles + 2);
        }
    }
    if (weld)
        hkGeometryUtils::weldVertices(geometry, 0.0f);
}
}   // namespace f4m_1415e0bf0

// @f4 0x1415f6380
// hknpCompressedMeshShapeInternals::ShapeCastQueryBase::processLeaf   hknpcompressedmeshshapeinternals.h:431
namespace f4m_1415f6390 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector DAT_142dbe680;
extern const hkIntVector DAT_142dbe690;
extern const hkIntVector DAT_142dbe6a0;
extern const hkIntVector DAT_142dbe6b0;
extern const hkIntVector DAT_142dbe6c0;
extern const hkIntVector DAT_142dbe6d0;
extern const hkVector4f DAT_14382ab80;
extern const hkVector4f DAT_14382ab90;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, DAT_142dbe6d0);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, DAT_142dbe6c0);
		hkIntVector x; x.setAnd(DAT_142dbe6b0, value);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		v.mul(scale);
		vertexOut.setAdd(offset, v);
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, DAT_142dbe6a0);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, DAT_142dbe690);
		hkIntVector x; x.setAnd(value, DAT_142dbe680);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
	enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpShapeType
{
	enum Enum { CONVEX };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void getVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				goto shared;
			}
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			return;

		shared:
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder.m_offset, m_sharedDecoder.m_scale, vertexOut);
		}

		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int getSwappedIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int decodeCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(DAT_14382ab80);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(DAT_14382ab90);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[getSwappedIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[getSwappedIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[getSwappedIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitive(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* buildCustomShape(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitive(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitive(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			decodeCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				shapeVertices[i].mul(scale);
				shapeVertices[i].setInt24W(i);
			}
if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline void processLeaf(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes = 1;
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				getVertex(primitive.m_indices[0], vertices[0]);
				getVertex(primitive.m_indices[1], vertices[1]);
				getVertex(primitive.m_indices[2], vertices[2]);
				getVertex(primitive.m_indices[3], vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = buildCustomShape(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		void processLeaf(const NodeContext& leaf);

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}

// src: PC_PDB_2019 0x1415f6390
void hknpCompressedMeshShapeInternals::ShapeCastQueryBase::processLeaf(const NodeContext& leaf)
{
	processLeaf(leaf.m_node->getData());
}
}   // namespace f4m_1415f6390

