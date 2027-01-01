#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <utility>
#include "havok_base.h"
#include <limits.h>

// @f4 0x140824770
// `anonymous namespace'::notImplementedClosestPoints   hknpcollisionquerydispatcher.inl:151
namespace f4m_140824780 {
// Does nothing (an empty override or callback).
void notImplementedClosestPoints_f()
{
}
}   // namespace f4m_140824780

// @f4 0x140824780
// `anonymous namespace'::nopClosestPoints   hknpcollisionquerydispatcher.inl:162
namespace f4m_140824790 {
// Does nothing (an empty override or callback).
void nopClosestPoints_f()
{
}
}   // namespace f4m_140824790

// @f4 0x140824790
// `anonymous namespace'::notImplementedShapeCast   hknpcollisionquerydispatcher.inl:173
namespace f4m_1408247a0 {
// Does nothing (an empty override or callback).
void notImplementedShapeCast_f()
{
}
}   // namespace f4m_1408247a0

// @f4 0x1408247a0
// `anonymous namespace'::nopShapeCast   hknpcollisionquerydispatcher.inl:184
namespace f4m_1408247b0 {
// Does nothing (an empty override or callback).
void nopShapeCast_f()
{
}
}   // namespace f4m_1408247b0

// @f4 0x14082d080
// `anonymous namespace'::_initializeGetClosestPoints   hknpcollisionquerydispatcher.inl:1009
namespace f4m_14082d090 {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char notImplementedClosestPoints_f;
extern char hknpClosestPointFuncs_convexVsCompressedMesh_2;
extern char hknpClosestPointFuncs_convexVsExternMesh_2;
extern char hknpClosestPointFuncs_convexVsStaticCompound_2;
extern char hknpClosestPointFuncs_convexVsDynamicCompound_2;
extern char hknpClosestPointFuncs_convexVsHeightField_2;
extern char hknpClosestPointFuncs_compressedMeshVsCompressedMesh_2;
extern char hknpClosestPointFuncs_heightFieldVsCompressedMesh_2;
extern char hknpClosestPointFuncs_heightFieldVsHeightfield_2;
extern char nopClosestPoints_f;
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
            RegisterEntry(0xFFFFFFFFu, table, row, column, &notImplementedClosestPoints_f);
        }
        table->entry[row][0] = &nopClosestPoints_f;
        table->entry[0][row] = &nopClosestPoints_f;
    }
    RegisterEntry(mask, table, 1, 1, &hknpClosestPointFuncs_convexVsConvex);
    RegisterEntry(mask, table, 1, 2, &hknpClosestPointFuncs_convexVsCompressedMesh_2);
    RegisterEntry(mask, table, 2, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_2);
    RegisterEntry(mask, table, 1, 3, &hknpClosestPointFuncs_convexVsExternMesh_2);
    RegisterEntry(mask, table, 3, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_4);
    RegisterEntry(mask, table, 1, 4, &hknpClosestPointFuncs_convexVsStaticCompound_2);
    RegisterEntry(mask, table, 4, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_6);
    RegisterEntry(mask, table, 1, 5, &hknpClosestPointFuncs_convexVsDynamicCompound_2);
    RegisterEntry(mask, table, 5, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_3);
    RegisterEntry(mask, table, 1, 6, &hknpClosestPointFuncs_convexVsHeightField_2);
    RegisterEntry(mask, table, 6, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_5);
    RegisterEntry(mask, table, 2, 2, &hknpClosestPointFuncs_compressedMeshVsCompressedMesh_2);
    RegisterEntry(mask, table, 6, 2, &hknpClosestPointFuncs_heightFieldVsCompressedMesh_2);
    RegisterEntry(mask, table, 2, 6, &hknpClosestPointFuncs_getClosestPointsFlipped_8);
    RegisterEntry(mask, table, 6, 6, &hknpClosestPointFuncs_heightFieldVsHeightfield_2);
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
}   // namespace f4m_14082d090

// @f4 0x14082d450
// `anonymous namespace'::_initializeShapeCast   hknpcollisionquerydispatcher.inl:1090
namespace f4m_14082d460 {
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
void unwrapLodShapeShapeCastFunc_2();
void unwrapLodShapeShapeCastFunc_f();
void unwrapScaledConvexShapeShapeCastFunc_f();
void unwrapScaledConvexShapeShapeCastFunc_2();
void unwrapMaskedShapeShapeCastFunc_3();
void unwrapLodShapeShapeCastFunc_3();
void unwrapScaledConvexShapeShapeCastFunc_3();
}

typedef void (*DispatchFn_14082d460)();

struct DispatchTable_14082d460 {
    DispatchFn_14082d460 entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn_14082d460 fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn_14082d460 fnAB, DispatchFn_14082d460 fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock_14082d460(int shapeMask, DispatchTable_14082d460& table, int col, DispatchFn_14082d460 fnPair1, DispatchFn_14082d460 fnCol) {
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
void InitializeCastShapeFunctions_14082d460(int shapeMask, DispatchTable_14082d460& table) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            table.set(-1, i, j, notImplementedShapeCast_f);
        }
        table.set(-1, i, 0, nopShapeCast_f);
        table.set(-1, 0, i, nopShapeCast_f);
    }
    table.set(shapeMask, 1, 1, hknpCastShapeFuncs_castShapeConvex);

    SetCastBlock_14082d460(shapeMask, table, 6, hknpCastShapeFuncs_shapeCastFlipped, hknpCastShapeFuncs_castShapeFunc_4);
    SetCastBlock_14082d460(shapeMask, table, 2, hknpCastShapeFuncs_shapeCastFlipped_2, hknpCastShapeFuncs_castShapeFunc);
    SetCastBlock_14082d460(shapeMask, table, 3, hknpCastShapeFuncs_shapeCastFlipped_3, hknpCastShapeFuncs_castShapeFunc_3);
    SetCastBlock_14082d460(shapeMask, table, 4, hknpCastShapeFuncs_shapeCastFlipped_4, hknpCastShapeFuncs_castShapeFunc_5);
    SetCastBlock_14082d460(shapeMask, table, 5, hknpCastShapeFuncs_shapeCastFlipped_5, hknpCastShapeFuncs_castShapeFunc_2);

    for (int i = 0; i < 11; ++i) {
        table.setSymmetric(shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_f, unwrapMaskedShapeShapeCastFunc_2);
        table.setSymmetric(shapeMask, 7, i, unwrapLodShapeShapeCastFunc_2, unwrapLodShapeShapeCastFunc_f);
        table.setSymmetric(shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_f, unwrapScaledConvexShapeShapeCastFunc_2);
    }
    table.set(shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_3);
    table.set(shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_3);
    table.set(shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_3);
}
}   // namespace f4m_14082d460

// @f4 0x14082d770
// `anonymous namespace'::_initializeUnwrapClosestPointsFunctions   hknpcollisionquerydispatcher.inl:955
namespace f4m_14082d780 {
class hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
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

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*);

void unwrapMaskedShapeClosestPointsFunc_f(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_f(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_f(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_2(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_3(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ClosestPointsFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the closest-points dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x14082d780
void _initializeUnwrapClosestPointsFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable)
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
}   // namespace f4m_14082d780

// @f4 0x14082d8a0
// `anonymous namespace'::_initializeUnwrapShapeCastFunctions   hknpcollisionquerydispatcher.inl:983
namespace f4m_14082d8b0 {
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
void unwrapLodShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_f(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_2(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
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
// src: PC_PDB_2019 0x14082d8b0
void _initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_f);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeShapeCastFunc_2);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeShapeCastFunc_2);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeShapeCastFunc_f);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_f);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeShapeCastFunc_2);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_3);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_3);
}
}
}   // namespace f4m_14082d8b0
