#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include <atomic>
#include <utility>
#include <new>
#include "hkcdRay.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include <string.h>
#include <algorithm>

// @f4 0x1414c2580
// `anonymous namespace'::notImplementedClosestPoints   hknpcollisionquerydispatcher.inl:151
namespace f4m_1414c2590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void notImplementedClosestPoints_f()
{
}
}   // namespace f4m_1414c2590

// @f4 0x1414c2590
// `anonymous namespace'::nopClosestPoints   hknpcollisionquerydispatcher.inl:162
namespace f4m_1414c25a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void nopClosestPoints_f()
{
}
}   // namespace f4m_1414c25a0

// @f4 0x1414c25a0
// `anonymous namespace'::notImplementedShapeCast   hknpcollisionquerydispatcher.inl:173
namespace f4m_1414c25b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void notImplementedShapeCast_f()
{
}
}   // namespace f4m_1414c25b0

// @f4 0x1414c25b0
// `anonymous namespace'::nopShapeCast   hknpcollisionquerydispatcher.inl:184
namespace f4m_1414c25c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void nopShapeCast_f()
{
}
}   // namespace f4m_1414c25c0

// @f4 0x1414cd870
// hknpDeactivationManager::operator new   hknpdeactivationmanager.h:95
namespace f4m_1414cd880 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpDeactivationManager_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xc8);
}
}   // namespace f4m_1414cd880

// @f4 0x1414ce180
// hknpDeactivationManager::operator delete   hknpdeactivationmanager.h:95
namespace f4m_1414ce190 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpDeactivationManager_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xc8);
    }
}
}   // namespace f4m_1414ce190

// @f4 0x1414d17c0
// `anonymous namespace'::_initializeGetClosestPoints   hknpcollisionquerydispatcher.inl:1009
namespace f4m_1414d17d0 {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char notImplementedClosestPoints_2;
extern char hknpClosestPointFuncs_convexVsCompressedMesh;
extern char hknpClosestPointFuncs_convexVsExternMesh;
extern char hknpClosestPointFuncs_convexVsStaticCompound;
extern char hknpClosestPointFuncs_convexVsDynamicCompound;
extern char hknpClosestPointFuncs_convexVsHeightField;
extern char hknpClosestPointFuncs_compressedMeshVsCompressedMesh;
extern char hknpClosestPointFuncs_heightFieldVsCompressedMesh;
extern char hknpClosestPointFuncs_heightFieldVsHeightfield;
extern char nopClosestPoints_2;
extern char hknpClosestPointFuncs_convexVsConvex;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_2;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_4;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_6;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_3;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_5;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_8;
extern char hknpClosestPointFuncs_externMeshVsShape;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_7;
extern char hknpClosestPointFuncs_compoundVsShape;
extern char hknpClosestPointFuncs_getClosestPointsFlipped;
extern char hknpClosestPointFuncs_compoundVsCompound;
extern char unwrapMaskedShapeClosestPointsFunc_f;
extern char unwrapMaskedShapeClosestPointsFunc_2;
extern char unwrapLodShapeClosestPointsFunc_3;
extern char unwrapLodShapeClosestPointsFunc_f;
extern char unwrapScaledConvexShapeClosestPointsFunc_f;
extern char unwrapScaledConvexShapeClosestPointsFunc_2;
extern char unwrapMaskedShapeClosestPointsFunc_3;
extern char unwrapLodShapeClosestPointsFunc_2;
extern char unwrapScaledConvexShapeClosestPointsFunc_3;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void initializeGetClosestPoints(unsigned int mask, HandlerTable* table)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, table, row, column, &notImplementedClosestPoints_2);
        }
        table->entry[row][0] = &nopClosestPoints_2;
        table->entry[0][row] = &nopClosestPoints_2;
    }
    RegisterEntry(mask, table, 1, 1, &hknpClosestPointFuncs_convexVsConvex);
    RegisterEntry(mask, table, 1, 2, &hknpClosestPointFuncs_convexVsCompressedMesh);
    RegisterEntry(mask, table, 2, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_2);
    RegisterEntry(mask, table, 1, 3, &hknpClosestPointFuncs_convexVsExternMesh);
    RegisterEntry(mask, table, 3, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_4);
    RegisterEntry(mask, table, 1, 4, &hknpClosestPointFuncs_convexVsStaticCompound);
    RegisterEntry(mask, table, 4, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_6);
    RegisterEntry(mask, table, 1, 5, &hknpClosestPointFuncs_convexVsDynamicCompound);
    RegisterEntry(mask, table, 5, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_3);
    RegisterEntry(mask, table, 1, 6, &hknpClosestPointFuncs_convexVsHeightField);
    RegisterEntry(mask, table, 6, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_5);
    RegisterEntry(mask, table, 2, 2, &hknpClosestPointFuncs_compressedMeshVsCompressedMesh);
    RegisterEntry(mask, table, 6, 2, &hknpClosestPointFuncs_heightFieldVsCompressedMesh);
    RegisterEntry(mask, table, 2, 6, &hknpClosestPointFuncs_getClosestPointsFlipped_8);
    RegisterEntry(mask, table, 6, 6, &hknpClosestPointFuncs_heightFieldVsHeightfield);
    RegisterEntry(mask, table, 3, 3, &hknpClosestPointFuncs_externMeshVsShape);
    RegisterEntry(mask, table, 3, 2, &hknpClosestPointFuncs_externMeshVsShape);
    RegisterEntry(mask, table, 2, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_7);
    RegisterEntry(mask, table, 3, 6, &hknpClosestPointFuncs_externMeshVsShape);
    RegisterEntry(mask, table, 6, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_7);
    RegisterEntry(mask, table, 4, 2, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 2, 4, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 4, 3, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 3, 4, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 4, 6, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 6, 4, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 4, 4, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 4, 5, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 5, 2, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 2, 5, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 5, 3, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 3, 5, &hknpClosestPointFuncs_getClosestPointsFlipped);
    RegisterEntry(mask, table, 5, 4, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 5, 5, &hknpClosestPointFuncs_compoundVsCompound);
    RegisterEntry(mask, table, 5, 6, &hknpClosestPointFuncs_compoundVsShape);
    RegisterEntry(mask, table, 6, 5, &hknpClosestPointFuncs_getClosestPointsFlipped);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(mask, table, 8, index, &unwrapMaskedShapeClosestPointsFunc_f);
        RegisterEntry(mask, table, index, 8, &unwrapMaskedShapeClosestPointsFunc_2);
        RegisterEntry(mask, table, 7, index, &unwrapLodShapeClosestPointsFunc_3);
        RegisterEntry(mask, table, index, 7, &unwrapLodShapeClosestPointsFunc_f);
        RegisterEntry(mask, table, 9, index, &unwrapScaledConvexShapeClosestPointsFunc_f);
        RegisterEntry(mask, table, index, 9, &unwrapScaledConvexShapeClosestPointsFunc_2);
    }
    RegisterEntry(mask, table, 8, 8, &unwrapMaskedShapeClosestPointsFunc_3);
    RegisterEntry(mask, table, 7, 7, &unwrapLodShapeClosestPointsFunc_2);
    RegisterEntry(mask, table, 9, 9, &unwrapScaledConvexShapeClosestPointsFunc_3);
}
}   // namespace f4m_1414d17d0

// @f4 0x1414d1b90
// `anonymous namespace'::_initializeShapeCast   hknpcollisionquerydispatcher.inl:1090
namespace f4m_1414d1ba0 {
extern "C" {
void notImplementedShapeCast_f();
void nopShapeCast_f();
void hknpCastShapeFuncs_castShapeConvex();
void hknpCastShapeFuncs_shapeCastFlipped();
void hknpCastShapeFuncs_castShapeFunc_4();
void hknpCastShapeFuncs_shapeCastFlipped_2();
void hknpCastShapeFuncs_castShapeFunc();
void hknpCastShapeFuncs_shapeCastFlipped_3();
void hknpCastShapeFuncs_castShapeFunc_3();
void hknpCastShapeFuncs_shapeCastFlipped_4();
void hknpCastShapeFuncs_castShapeFunc_5();
void hknpCastShapeFuncs_shapeCastFlipped_5();
void hknpCastShapeFuncs_castShapeFunc_2();
void unwrapMaskedShapeShapeCastFunc_f();
void unwrapMaskedShapeShapeCastFunc_2();
void unwrapLodShapeShapeCastFunc();
void unwrapLodShapeShapeCastFunc_2();
void unwrapScaledConvexShapeShapeCastFunc_2();
void unwrapScaledConvexShapeShapeCastFunc_f();
void unwrapMaskedShapeShapeCastFunc_3();
void unwrapLodShapeShapeCastFunc_3();
void unwrapScaledConvexShapeShapeCastFunc_3();
}

typedef void (*DispatchFn_1414d1ba0)();

struct DispatchTable_1414d1ba0 {
    DispatchFn_1414d1ba0 entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn_1414d1ba0 fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn_1414d1ba0 fnAB, DispatchFn_1414d1ba0 fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock_1414d1ba0(int shapeMask, DispatchTable_1414d1ba0& table, int col, DispatchFn_1414d1ba0 fnPair1, DispatchFn_1414d1ba0 fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions_1414d1ba0(int shapeMask, DispatchTable_1414d1ba0& table) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            table.set(-1, i, j, notImplementedShapeCast_f);
        }
        table.set(-1, i, 0, nopShapeCast_f);
        table.set(-1, 0, i, nopShapeCast_f);
    }
    table.set(shapeMask, 1, 1, hknpCastShapeFuncs_castShapeConvex);

    SetCastBlock_1414d1ba0(shapeMask, table, 6, hknpCastShapeFuncs_shapeCastFlipped, hknpCastShapeFuncs_castShapeFunc_4);
    SetCastBlock_1414d1ba0(shapeMask, table, 2, hknpCastShapeFuncs_shapeCastFlipped_2, hknpCastShapeFuncs_castShapeFunc);
    SetCastBlock_1414d1ba0(shapeMask, table, 3, hknpCastShapeFuncs_shapeCastFlipped_3, hknpCastShapeFuncs_castShapeFunc_3);
    SetCastBlock_1414d1ba0(shapeMask, table, 4, hknpCastShapeFuncs_shapeCastFlipped_4, hknpCastShapeFuncs_castShapeFunc_5);
    SetCastBlock_1414d1ba0(shapeMask, table, 5, hknpCastShapeFuncs_shapeCastFlipped_5, hknpCastShapeFuncs_castShapeFunc_2);

    for (int i = 0; i < 11; ++i) {
        table.setSymmetric(shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_f, unwrapMaskedShapeShapeCastFunc_2);
        table.setSymmetric(shapeMask, 7, i, unwrapLodShapeShapeCastFunc, unwrapLodShapeShapeCastFunc_2);
        table.setSymmetric(shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_2, unwrapScaledConvexShapeShapeCastFunc_f);
    }
    table.set(shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_3);
    table.set(shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_3);
    table.set(shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_3);
}
}   // namespace f4m_1414d1ba0

// @f4 0x1414d1eb0
// `anonymous namespace'::_initializeUnwrapClosestPointsFunctions   hknpcollisionquerydispatcher.inl:955
namespace f4m_1414d1ec0 {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeClosestPointsFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x1414d1ec0
void initializeUnwrapClosestPointsFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeClosestPointsFunc_f);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeClosestPointsFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeClosestPointsFunc_3);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeClosestPointsFunc_f);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeClosestPointsFunc_f);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeClosestPointsFunc_2);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeClosestPointsFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeClosestPointsFunc_2);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeClosestPointsFunc_3);
}
}
}   // namespace f4m_1414d1ec0

// @f4 0x1414d1fe0
// `anonymous namespace'::_initializeUnwrapShapeCastFunctions   hknpcollisionquerydispatcher.inl:983
namespace f4m_1414d1ff0 {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeShapeCastFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_3(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x1414d1ff0
void initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_f);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeShapeCastFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeShapeCastFunc);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeShapeCastFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_2);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeShapeCastFunc_f);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_3);
}
}
}   // namespace f4m_1414d1ff0
