#include "f4_common.h"
#include <math.h>
#include <stddef.h>
#include <stdarg.h>
#include <new>
#include <string.h>
#include <atomic>

// @f4 0x1421d0570
// Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::Ptr<Scaleform::Render::ShapeDataInterface><Scaleform::Render::ShapeDataInterface>   sf_refcount.h:409
namespace f4m_1421d0580 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421d0580

// @f4 0x1421d0f50
// Scaleform::Render::ComputeBoundsFillAndStrokes<Scaleform::Render::Matrix2x4<float> >   render_boundbox.h:616
namespace f4m_1421d0f60 {
namespace Scaleform { namespace Render {

enum BoundEdges { BoundEdges_Fill = 0 };

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
    Rect() : x1(1e30f), y1(1e30f), x2(-1e30f), y2(-1e30f) {}
};

template <class T>
class Matrix2x4 { public: T m[2][4]; };

struct StrokeGenerator;
struct ToleranceParams;

class ShapeDataInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned GetPathCount() const;
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Rewind() const;
};

template <class Matrix>
void ExpandBoundsToFill(const ShapeDataInterface& shape, const Matrix& trans, Rect<float>* bounds, BoundEdges edges);

template <class Matrix>
void ExpandBoundsToStrokes(const ShapeDataInterface& shape, const Matrix& trans, StrokeGenerator* gen, const ToleranceParams& tol, Rect<float>* bounds);

// src: PC_PDB_2019 0x1421d0f60
template <class Matrix>
Rect<float> ComputeBoundsFillAndStrokes(const ShapeDataInterface& shape, const Matrix& trans, StrokeGenerator* gen, const ToleranceParams& tol, BoundEdges edgesToCheck)
{
    Rect<float> bounds;
    ExpandBoundsToFill(shape, trans, &bounds, edgesToCheck);
    if (shape.GetPathCount())
    {
        shape.Rewind();
        ExpandBoundsToStrokes(shape, trans, gen, tol, &bounds);
    }
    return bounds;
}

template Rect<float> ComputeBoundsFillAndStrokes<Matrix2x4<float> >(const ShapeDataInterface&, const Matrix2x4<float>&, StrokeGenerator*, const ToleranceParams&, BoundEdges);

} }
}   // namespace f4m_1421d0f60

// @f4 0x1421d0ff0
// Scaleform::Render::ComputeBoundsFillAndStrokesSimplified<Scaleform::Render::Matrix2x4<float> >   render_boundbox.h:314
namespace f4m_1421d1000 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    unsigned int m8; // +0x8
    unsigned int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};

void Scaleform_Render_ExpandBoundsToFill(void*, void*, Object*);
void Scaleform_Render_ExpandBoundsToStrokesSimplified(void*, void*, void*);

void* Scaleform_Render_ComputeBoundsFillAndStrokesSimplified(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = 0x7149f2ca;
    apArg1->m4 = 0x7149f2ca;
    apArg1->m8 = 0xf149f2ca;
    apArg1->mc = 0xf149f2ca;
    Scaleform_Render_ExpandBoundsToFill(apArg2, apArg3, apArg1);
    if (apArg2->vf3() != 0)
    {
        apArg2->vf7();
        Scaleform_Render_ExpandBoundsToStrokesSimplified(apArg2, apArg3, apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d1000

// @f4 0x1421d1220
// Scaleform::Render::ComputeBoundsRoundStrokeSorter<Scaleform::Render::Matrix2x4<float> >   render_boundbox.h:339
namespace f4m_1421d1230 {
// src: PC_PDB_2019 0x1421d1230 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min, Max); forced inline because the library declares them so
        template <typename T>
        __forceinline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }

        template <typename T>
        __forceinline const T Max(const T a, const T b)
        {
            return (b < a) ? a : b;
        }
    }

    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        struct ShapePosInfo;
        class ShapeDataInterface;

        template <class T>
        class Matrix2x4;

        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, ExpandToPoint, IsNormal)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }

            inline Rect<T>& ExpandToPoint(T x, T y);
            bool IsNormal() const { return (this->x2 >= this->x1) && (this->y2 >= this->y1); }
        };

        template <class T>
        inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
        {
            this->x1 = Alg::Min<T>(this->x1, x);
            this->y1 = Alg::Min<T>(this->y1, y);
            this->x2 = Alg::Max<T>(this->x2, x);
            this->y2 = Alg::Max<T>(this->y2, y);
            return *this;
        }

        // src: PDB 1.10.155 (members, GetSize, operator[]): pages of 1 << Shift elements
        template <class T, unsigned int Shift, unsigned int PoolGrowth>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }
            const T& operator[](unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        namespace Math2D
        {
            // src: PDB 1.10.155 (enumerators)
            enum SegmentType
            {
                Seg_MoveTo = 0,
                Seg_LineTo = 1,
                Seg_QuadTo = 2,
                Seg_CubicTo = 3,
                Seg_EndPath = 4
            };

            // src: PDB 1.10.155 (helpers and their parameters)
            // the parameter of the quadratic's turning point in one coordinate, or -1 when it has none
            inline float QuadCurveExtremum(float x1, float x2, float x3)
            {
                float denominator = 2 * x2 - x1 - x3;
                return (denominator == 0) ? -1 : (x2 - x1) / denominator;
            }

            // the point at parameter t on a quadratic curve (de Casteljau)
            inline void PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x,
                                         float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                *x = ax + t * (bx - ax);
                *y = ay + t * (by - ay);
            }

            // the point at parameter t on a cubic curve (de Casteljau)
            inline void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                          float t, float* x, float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                float cx = x3 + t * (x4 - x3);
                float cy = y3 + t * (y4 - y3);

                float abx = ax + t * (bx - ax);
                float aby = ay + t * (by - ay);
                float bcx = bx + t * (cx - bx);
                float bcy = by + t * (cy - by);

                *x = abx + t * (bcx - abx);
                *y = aby + t * (bcy - aby);
            }

            // the parameters of the cubic's turning points in one coordinate (-1 where there is none): the roots of
            // its derivative, a quadratic; a nearly vanishing leading term leaves the linear case
            inline void CubicCurveExtremum(float x1, float x2, float x3, float x4, float* t1, float* t2)
            {
                float cubic = x4 - 3 * x3 + 3 * x2 - x1;
                float quadratic = x3 - 2 * x2 + x1;
                float linear = x2 - x1;
                float discriminant;
                float epsilon = 0.001f;
                *t1 = -1;
                *t2 = -1;

                if (fabsf(cubic) > epsilon)
                {
                    discriminant = quadratic * quadratic - cubic * linear;
                    if (discriminant > 0)
                    {
                        discriminant = sqrtf(discriminant);
                        *t1 = -(quadratic - discriminant) / cubic;
                        *t2 = -(quadratic + discriminant) / cubic;
                    }
                    else if (discriminant == 0)
                    {
                        *t1 = -quadratic / cubic;
                    }
                }
                else
                {
                    if (fabsf(quadratic) > epsilon)
                        *t1 = -linear / (2 * quadratic);
                }
            }
        }

        // src: PDB 1.10.155 (members, accessors): the sorted stroke paths; a path's vertex count keeps flags in its top
        // bits, and a vertex index past the count wraps to the path's start
        class StrokeSorter
        {
        public:
            struct VertexType
            {
                float x;
                float y;
                float Dist;
                unsigned char segType;
                bool snapX;
                bool snapY;
            };

            struct PathType
            {
                unsigned int start;
                unsigned int numVer;
            };

            unsigned int GetPathCount() const { return (unsigned int)OutPaths.GetSize(); }

            unsigned int GetVertexCount(unsigned int pathIndex) const { return OutPaths[pathIndex].numVer & 0x0FFFFFFF; }

            const VertexType& GetVertex(unsigned int pathIndex, unsigned int vertexIndex) const
            {
                const PathType& path = OutPaths[pathIndex];
                unsigned int count = path.numVer & 0x0FFFFFFF;
                return OutVertices[path.start + ((vertexIndex < count) ? vertexIndex : vertexIndex - count)];
            }

            uint8_t unknown000[0x78];
            ArrayPaged<VertexType, 4, 16> OutVertices;
            ArrayPaged<PathType, 4, 16> OutPaths;
            unsigned int LastVertex;
        };

        // src: PDB 1.10.155 (member)
        struct StrokeGenerator
        {
            uint8_t unknown000[0xa8];
            StrokeSorter mStrokeSorter;
        };

        template <class Transformer>
        ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned int strokeStyleIdx,
                                        const Transformer& trans, StrokeGenerator* gen);

        // The bounds of a stroke with round joins and caps: the bounds of its sorted paths (curves by their end points
        // and turning points) grown by half the stroke width.
        template <class Transformer>
        Rect<float> ComputeBoundsRoundStrokeSorter(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                   unsigned int strokeStyleIdx, const Transformer& trans, float scaledWidth,
                                                   StrokeGenerator* gen);

        template <>
        Rect<float> ComputeBoundsRoundStrokeSorter<Matrix2x4<float> >(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                                    unsigned int strokeStyleIdx,
                                                                    const Matrix2x4<float>& trans, float scaledWidth,
                                                                    StrokeGenerator* gen)
        {
            Rect<float> box(1e30f, 1e30f, -1e30f, -1e30f);
            AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);

            unsigned int pathIndex, vertexIndex;
            for (pathIndex = 0; pathIndex < gen->mStrokeSorter.GetPathCount(); ++pathIndex)
            {
                unsigned int count = gen->mStrokeSorter.GetVertexCount(pathIndex);
                float previousX = 0;
                float previousY = 0;
                for (vertexIndex = 0; vertexIndex < count;)
                {
                    const StrokeSorter::VertexType& point1 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);

                    if (point1.segType == Math2D::Seg_MoveTo || point1.segType == Math2D::Seg_LineTo)
                    {
                        box.ExpandToPoint(previousX = point1.x, previousY = point1.y);
                    }
                    else if (point1.segType == Math2D::Seg_QuadTo)
                    {
                        const StrokeSorter::VertexType& point2 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);
                        float px, py, param;
                        param = Math2D::QuadCurveExtremum(previousX, point1.x, point2.x);
                        if (param > 0 && param < 1)
                        {
                            Math2D::PointOnQuadCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, param, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        param = Math2D::QuadCurveExtremum(previousY, point1.y, point2.y);
                        if (param > 0 && param < 1)
                        {
                            Math2D::PointOnQuadCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, param, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        box.ExpandToPoint(point2.x, point2.y);
                        previousX = point2.x;
                        previousY = point2.y;
                    }
                    else if (point1.segType == Math2D::Seg_CubicTo)
                    {
                        const StrokeSorter::VertexType& point2 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);
                        const StrokeSorter::VertexType& point3 = gen->mStrokeSorter.GetVertex(pathIndex, vertexIndex++);

                        float px, py, t1, t2;
                        Math2D::CubicCurveExtremum(previousX, point1.x, point2.x, point3.x, &t1, &t2);
                        if (t1 > 0 && t1 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t1, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        if (t2 > 0 && t2 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t2, &px, &py);
                            box.ExpandToPoint(px, py);
                        }

                        Math2D::CubicCurveExtremum(previousY, point1.y, point2.y, point3.y, &t1, &t2);
                        if (t1 > 0 && t1 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t1, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        if (t2 > 0 && t2 < 1)
                        {
                            Math2D::PointOnCubicCurve(previousX, previousY, point1.x, point1.y, point2.x, point2.y, point3.x, point3.y, t2, &px, &py);
                            box.ExpandToPoint(px, py);
                        }
                        box.ExpandToPoint(point3.x, point3.y);
                        previousX = point3.x;
                        previousY = point3.y;
                    }
                }
            }

            if (box.IsNormal())
            {
                scaledWidth /= 2;
                box.x1 -= scaledWidth;
                box.y1 -= scaledWidth;
                box.x2 += scaledWidth;
                box.y2 += scaledWidth;
            }
            return box;
        }
    }
}
}   // namespace f4m_1421d1230

// @f4 0x1421d2850
// Scaleform::Render::ExpandBoundsToPath<Scaleform::Render::Matrix2x4<float> >   render_boundbox.h:88
namespace f4m_1421d2860 {
// src: PC_PDB_2019 0x1421d2860 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min, Max); forced inline because the library declares them so
        template <typename T>
        __forceinline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }

        template <typename T>
        __forceinline const T Max(const T a, const T b)
        {
            return (b < a) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        struct ShapePosInfo;

        // src: PDB 1.10.155 (members)
        template <class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        // src: PDB 1.10.155 (base, Transform)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            inline void Transform(T* x, T* y) const;
        };

        // the point through the matrix: rotation and scale, then translation
        template <class T>
        inline void Matrix2x4<T>::Transform(T* x, T* y) const
        {
            T originalX = *x;
            T originalY = *y;
            *x = this->M[0][0] * originalX + this->M[0][1] * originalY + this->M[0][3];
            *y = this->M[1][0] * originalX + this->M[1][1] * originalY + this->M[1][3];
        }

        // src: PDB 1.10.155 (enumerators)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2,
            Edge_CubicTo = 3,
            Edge_MaxCoord = 6
        };

        struct FillStyleType;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (slots 0 to 9)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int idx, FillStyleType* p) const = 0;
            virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const = 0;
            virtual unsigned int GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned int* styles) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
        };
        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructor, ExpandToPoint)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }

            inline Rect<T>& ExpandToPoint(T x, T y);
        };

        template <class T>
        inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
        {
            this->x1 = Alg::Min<T>(this->x1, x);
            this->y1 = Alg::Min<T>(this->y1, y);
            this->x2 = Alg::Max<T>(this->x2, x);
            this->y2 = Alg::Max<T>(this->y2, y);
            return *this;
        }

        namespace Math2D
        {
            // src: PDB 1.10.155 (enumerators)
            enum SegmentType
            {
                Seg_MoveTo = 0,
                Seg_LineTo = 1,
                Seg_QuadTo = 2,
                Seg_CubicTo = 3,
                Seg_EndPath = 4
            };

            // src: PDB 1.10.155 (helpers and their parameters)
            // the parameter of the quadratic's turning point in one coordinate, or -1 when it has none
            inline float QuadCurveExtremum(float x1, float x2, float x3)
            {
                float denominator = 2 * x2 - x1 - x3;
                return (denominator == 0) ? -1 : (x2 - x1) / denominator;
            }

            // the point at parameter t on a quadratic curve (de Casteljau)
            inline void PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x,
                                         float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                *x = ax + t * (bx - ax);
                *y = ay + t * (by - ay);
            }

            // the point at parameter t on a cubic curve (de Casteljau)
            inline void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                          float t, float* x, float* y)
            {
                float ax = x1 + t * (x2 - x1);
                float ay = y1 + t * (y2 - y1);
                float bx = x2 + t * (x3 - x2);
                float by = y2 + t * (y3 - y2);
                float cx = x3 + t * (x4 - x3);
                float cy = y3 + t * (y4 - y3);

                float abx = ax + t * (bx - ax);
                float aby = ay + t * (by - ay);
                float bcx = bx + t * (cx - bx);
                float bcy = by + t * (cy - by);

                *x = abx + t * (bcx - abx);
                *y = aby + t * (bcy - aby);
            }

            // the parameters of the cubic's turning points in one coordinate (-1 where there is none): the roots of
            // its derivative, a quadratic; a nearly vanishing leading term leaves the linear case
            inline void CubicCurveExtremum(float x1, float x2, float x3, float x4, float* t1, float* t2)
            {
                float cubic = x4 - 3 * x3 + 3 * x2 - x1;
                float quadratic = x3 - 2 * x2 + x1;
                float linear = x2 - x1;
                float discriminant;
                float epsilon = 0.001f;
                *t1 = -1;
                *t2 = -1;

                if (fabsf(cubic) > epsilon)
                {
                    discriminant = quadratic * quadratic - cubic * linear;
                    if (discriminant > 0)
                    {
                        discriminant = sqrtf(discriminant);
                        *t1 = -(quadratic - discriminant) / cubic;
                        *t2 = -(quadratic + discriminant) / cubic;
                    }
                    else if (discriminant == 0)
                    {
                        *t1 = -quadratic / cubic;
                    }
                }
                else
                {
                    if (fabsf(quadratic) > epsilon)
                        *t1 = -linear / (2 * quadratic);
                }
            }
        }

        template <class Transformer>
        void ExpandBoundsToPath(const ShapeDataInterface& shape, const Transformer& trans, ShapePosInfo* pos, float* coord,
                                Rect<float>* bounds);

        // Grows bounds to one path of the shape, read from pos on and transformed: its points, and the turning points
        // of its curves.
        template <>
        void ExpandBoundsToPath<Matrix2x4<float> >(const ShapeDataInterface& shape, const Matrix2x4<float>& trans,
                                                   ShapePosInfo* pos, float* coord, Rect<float>* bounds)
        {
            trans.Transform(&coord[0], &coord[1]);
            bounds->ExpandToPoint(coord[0], coord[1]);
            float previousX = coord[0];
            float previousY = coord[1];

            PathEdgeType edgeKind;
            while ((edgeKind = shape.ReadEdge(pos, coord)) != Edge_EndPath)
            {
                if (edgeKind == Edge_LineTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    bounds->ExpandToPoint(coord[0], coord[1]);
                    previousX = coord[0];
                    previousY = coord[1];
                }
                else if (edgeKind == Edge_QuadTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    trans.Transform(&coord[2], &coord[3]);

                    float px, py, param;
                    param = Math2D::QuadCurveExtremum(previousX, coord[0], coord[2]);
                    if (param > 0 && param < 1)
                    {
                        Math2D::PointOnQuadCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], param, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    param = Math2D::QuadCurveExtremum(previousY, coord[1], coord[3]);
                    if (param > 0 && param < 1)
                    {
                        Math2D::PointOnQuadCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], param, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    bounds->ExpandToPoint(coord[2], coord[3]);
                    previousX = coord[2];
                    previousY = coord[3];
                }
                else if (edgeKind == Edge_CubicTo)
                {
                    trans.Transform(&coord[0], &coord[1]);
                    trans.Transform(&coord[2], &coord[3]);
                    // the game's code transforms coord[3] and coord[4] here (as the library does), not the last point
                    trans.Transform(&coord[3], &coord[4]);

                    float px, py, t1, t2;

                    Math2D::CubicCurveExtremum(previousX, coord[0], coord[2], coord[4], &t1, &t2);
                    if (t1 > 0 && t1 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t1, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    if (t2 > 0 && t2 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t2, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }

                    Math2D::CubicCurveExtremum(previousY, coord[1], coord[3], coord[5], &t1, &t2);
                    if (t1 > 0 && t1 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t1, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }
                    if (t2 > 0 && t2 < 1)
                    {
                        Math2D::PointOnCubicCurve(previousX, previousY, coord[0], coord[1], coord[2], coord[3], coord[4], coord[5],
                                                  t2, &px, &py);
                        bounds->ExpandToPoint(px, py);
                    }

                    bounds->ExpandToPoint(coord[4], coord[5]);
                    previousX = coord[4];
                    previousY = coord[5];
                }
            }
        }    }
}
}   // namespace f4m_1421d2860

// @f4 0x1421d3f10
// Scaleform::Render::HitTestFillAndStrokes<Scaleform::Render::TransformerBase>   render_hittest.h:484
namespace f4m_1421d3f20 {
struct Object_1421d3f20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

bool Scaleform_Render_HitTestFill(Object_1421d3f20* object);
bool Scaleform_Render_HitTestShapeStrokes(Object_1421d3f20* object, void* arg, float a, float b, uint64_t p1, uint64_t p2);

bool Scaleform_Render_HitTestFillAndStrokes(Object_1421d3f20* object, void* arg, float a, float b, uint64_t p1, uint64_t p2)
{
    if (Scaleform_Render_HitTestFill(object))
        return true;

    if (object->unk18() != 0) {
        object->unk38();
        return Scaleform_Render_HitTestShapeStrokes(object, arg, a, b, p1, p2);
    }

    return false;
}
}   // namespace f4m_1421d3f20

// @f4 0x1421d43c0
// Scaleform::Render::HitTestRoundJoinStroke<Scaleform::Render::TransformerBase>   render_hittest.h:266
namespace f4m_1421d43d0 {
namespace Scaleform {
namespace Render {
class ShapeDataInterface;
struct ShapePosInfo;
class TransformerBase;
struct ToleranceParams;
class VertexPath {
public:
  virtual ~VertexPath();
  virtual void Clear();
  virtual float GetLastX() const;
  virtual float GetLastY() const;
  virtual void AddVertex(float, float);
};
struct StrokeSorter {
  struct PathType {
    unsigned start, numVer;
    unsigned count() const { return numVer & 0x0fffffff; }
  };
  struct VertexType {
    float x, y, Dist;
    unsigned char segType, snapX, snapY;
  };
  template <class T> struct Paged {
    void *pHeap;
    size_t Size, NumPages, MaxPages;
    T **Pages;
    const T &operator[](size_t i) const { return Pages[i >> 4][i & 15]; }
  };
  char sourcePathsAndSortOrder[120];
  Paged<VertexType> OutVertices;
  Paged<PathType> OutPaths;
  void *LastVertex;
  const VertexType &vertex(unsigned p, unsigned i) const {
    const PathType &path = OutPaths[p];
    unsigned n = path.count();
    if (i >= n)
      i -= n;
    return OutVertices[path.start + i];
  }
};
struct StrokeGenerator {
  char heapsAndStroker[168];
  StrokeSorter mStrokeSorter;
  VertexPath mPath;
};
extern int Scaleform_Render_AddStrokeToSorter(const ShapeDataInterface &, ShapePosInfo *, unsigned,
                         const TransformerBase &, StrokeGenerator *);
extern void Scaleform_Render_TessellateQuadCurve(VertexPath *, const ToleranceParams &, float, float,
                          float, float);
extern void Scaleform_Render_TessellateCubicCurve(VertexPath *, const ToleranceParams &, float, float,
                          float, float, float, float);
extern bool Scaleform_Render_HitTestRoundStroke(const VertexPath &, float, float, float);
template <class T>
bool HitTestRoundJoinStroke(const ShapeDataInterface &, ShapePosInfo *,
                            unsigned, const T &, float, float, float,
                            StrokeGenerator *, const ToleranceParams &);
// src: PC_PDB_2019 0x1421d43d0
template <>
bool HitTestRoundJoinStroke<TransformerBase>(
    const ShapeDataInterface &shape, ShapePosInfo *pos, unsigned strokeStyleIdx,
    const TransformerBase &trans, float scaledWidth, float x, float y,
    StrokeGenerator *gen, const ToleranceParams &tol) {
  Scaleform_Render_AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned p = 0; p < (unsigned)sorter.OutPaths.Size; ++p) {
    unsigned count = sorter.OutPaths[p].count();
    gen->mPath.Clear();
    for (unsigned i = 0; i < count;) {
      const StrokeSorter::VertexType &v = sorter.vertex(p, i++);
      if (v.segType >= 2) {
        if (v.segType == 2) {
          const StrokeSorter::VertexType &end = sorter.vertex(p, i++);
          Scaleform_Render_TessellateQuadCurve(&gen->mPath, tol, v.x, v.y, end.x, end.y);
        }
      } else
        gen->mPath.AddVertex(v.x, v.y);
      if (v.segType == 3) {
        const StrokeSorter::VertexType &c = sorter.vertex(p, i++);
        const StrokeSorter::VertexType &end = sorter.vertex(p, i++);
        Scaleform_Render_TessellateCubicCurve(&gen->mPath, tol, v.x, v.y, c.x, c.y, end.x, end.y);
      }
    }
    if (Scaleform_Render_HitTestRoundStroke(gen->mPath, scaledWidth, x, y))
      return true;
  }
  return false;
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d43d0

// @f4 0x1421d4eb0
// Scaleform::Ptr<Scaleform::Render::DashArray>::Ptr<Scaleform::Render::DashArray>   sf_refcount.h:402
namespace f4m_1421d4ec0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_2(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421d4ec0

// @f4 0x1421d4f00
// Scaleform::Ptr<Scaleform::Render::MorphShapeData>::Ptr<Scaleform::Render::MorphShapeData>   sf_refcount.h:397
namespace f4m_1421d4f10 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_3(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421d4f10

// @f4 0x1421d4f50
// Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::Ptr<Scaleform::Render::ShapeDataInterface>   sf_refcount.h:402
namespace f4m_1421d4f60 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_4(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421d4f60

// @f4 0x1421d4f90
// Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::Ptr<Scaleform::Render::ShapeDataInterface>   sf_refcount.h:397
namespace f4m_1421d4fa0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_5(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421d4fa0

// @f4 0x1421d51a0
// Scaleform::Render::MorphInterpolator::MorphInterpolator   render_shapemeshprovider.cpp:34
namespace f4m_1421d51b0 {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    float m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
    int m38;
    int m3c;
    int m40;
    int m44;
    int m48;
    int m4c;
    int m50;
    int m54;
    int m58;
    int m5c;
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    int m74;
    int m78;
    int m7c;
    int m80;
    int m84;
    int m88;
    int m8c;
    int m90;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
};

extern void* DAT_142d274a0;
extern void* DAT_142ec9870;
void Scaleform_RefCountImpl_AddRef(void*);

Object* Render_MorphInterpolator_ctor(Object* apArg1, void* apArg2, void* apArg3, float apArg4, Object2* apArg5)
{
    apArg1->m0 = &DAT_142d274a0;
    (&apArg1->m0)[0] = &DAT_142ec9870;
    (&apArg1->m8)[0] = 1;
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2);
    }
    apArg1->m10 = apArg2;
    if (apArg3 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg3);
    }
    apArg1->m18 = apArg3;
    (&apArg1->m20)[0] = apArg4;
    apArg1->m24 = apArg5->m0;
    apArg1->m28 = apArg5->m4;
    apArg1->m2c = apArg5->m8;
    apArg1->m30 = apArg5->mc;
    apArg1->m34 = apArg5->m10;
    apArg1->m38 = apArg5->m14;
    apArg1->m3c = apArg5->m18;
    apArg1->m40 = apArg5->m1c;
    apArg1->m44 = apArg5->m20;
    apArg1->m48 = apArg5->m24;
    apArg1->m4c = apArg5->m28;
    apArg1->m50 = apArg5->m2c;
    apArg1->m54 = apArg5->m30;
    apArg1->m58 = apArg5->m34;
    apArg1->m5c = apArg5->m0;
    apArg1->m60 = apArg5->m4;
    apArg1->m64 = apArg5->m8;
    apArg1->m68 = apArg5->mc;
    apArg1->m6c = apArg5->m10;
    apArg1->m70 = apArg5->m14;
    apArg1->m74 = apArg5->m18;
    apArg1->m78 = apArg5->m1c;
    apArg1->m7c = apArg5->m20;
    apArg1->m80 = apArg5->m24;
    apArg1->m84 = apArg5->m28;
    apArg1->m88 = apArg5->m2c;
    apArg1->m8c = apArg5->m30;
    apArg1->m90 = apArg5->m34;
    return apArg1;
}
}   // namespace f4m_1421d51b0

// @f4 0x1421d5590
// Scaleform::Render::StrokeStyleType::StrokeStyleType
namespace f4m_1421d55a0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct CopyTarget_1421d55a0
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t unk10;      
    uint32_t unk14;      
    void* unk18;         
    void* unk20;         
};

CopyTarget_1421d55a0* Render_StrokeStyleType_ctor(CopyTarget_1421d55a0* destination, const CopyTarget_1421d55a0* source)
{
    destination->unk00 = source->unk00;
    destination->unk04 = source->unk04;
    destination->unk08 = source->unk08;
    destination->unk0c = source->unk0c;
    destination->unk10 = source->unk10;

    if (source->unk18 != nullptr)
        Scaleform_RefCountImpl_AddRef(source->unk18);
    destination->unk18 = source->unk18;

    if (source->unk20 != nullptr)
        Scaleform_RefCountImpl_AddRef(source->unk20);
    destination->unk20 = source->unk20;

    return destination;
}
}   // namespace f4m_1421d55a0

// @f4 0x1421d57a0
// Scaleform::ArrayStaticBuffPOD<unsigned short,72,2>::~ArrayStaticBuffPOD<unsigned short,72,2>   sf_arraystaticbuff.h:38
namespace f4m_1421d57b0 {
struct Object2_1421d57b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

extern Object2_1421d57b0* Scaleform_Memory_pGlobalHeap;

struct Object_1421d57b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    void* unkA8;
};

void Scaleform_ArrayStaticBuffPOD_dtor(Object_1421d57b0* object)
{
    void* buffer = object->unkA8;
    void* inlineBuffer = &object->unk18;

    if (buffer != inlineBuffer)
        Scaleform_Memory_pGlobalHeap->unk60(buffer);

    object->unkA8 = inlineBuffer;
    object->unk08 = 0;
}
}   // namespace f4m_1421d57b0

// @f4 0x1421d5800
// Scaleform::ArrayStaticBuffPOD<unsigned int,16,2>::~ArrayStaticBuffPOD<unsigned int,16,2>   sf_arraystaticbuff.h:38
namespace f4m_1421d5810 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ArrayStaticBuffPOD
{
    void* pHeap;
    uint64_t Size;
    uint64_t Reserved;
    uint32_t Static[16];
    uint32_t* Data;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_dtor_2(ArrayStaticBuffPOD* const object)
{
    uint32_t* current = object->Data;
    uint32_t* head = object->Static;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->Data = head;
        object->Size = 0;
    }
    else
    {
        object->Data = head;
        object->Size = 0;
    }
}
}   // namespace f4m_1421d5810

// @f4 0x1421d5860
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::VertexOutput::Fill,16,2>::~ArrayStaticBuffPOD<Scaleform::Render::VertexOutput::Fill,16,2>   sf_arraystaticbuff.h:38
namespace f4m_1421d5870 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    void* unknown018;
    uint8_t unknown020[0x1f8];
    void* unknown218;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern "C" Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_dtor_3(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1421d5870

// @f4 0x1421d58c0
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType,32,2>::~ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType,32,2>   sf_arraystaticbuff.h:38
namespace f4m_1421d58d0 {
struct Object2_1421d58d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

extern Object2_1421d58d0* Scaleform_Memory_pGlobalHeap;

struct Object_1421d58d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t inlineBuffer[0x300];
    void* buffer;               
};

void Scaleform_ArrayStaticBuffPOD_dtor_4(Object_1421d58d0* object)
{
    void* buffer = object->buffer;
    void* inlineBuffer = &object->inlineBuffer[0];

    if (buffer != inlineBuffer)
        Scaleform_Memory_pGlobalHeap->unk60(buffer);

    object->buffer = inlineBuffer;
    object->unk08 = 0;
}
}   // namespace f4m_1421d58d0

// @f4 0x1421d5980
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::~ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolic
namespace f4m_1421d5990 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
};

void Scaleform_ArrayDataBase_dtor(void*);
void Scaleform_ArrayDataBase_dtor_2(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void Render_ShapeDataFloatTempl_dtor(Object* apArg1)
{
    Scaleform_ArrayDataBase_dtor_2(&apArg1->m30);
    Scaleform_ArrayDataBase_dtor(&apArg1->m18);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1421d5990

// @f4 0x1421d5a10
// Scaleform::Render::MeshProvider_KeySupport::~MeshProvider_KeySupport   render_meshkey.h:148
namespace f4m_1421d5a20 {
extern uint8_t DAT_142ec96e0;
extern uint8_t DAT_142ec96f0;
extern uint8_t DAT_142ec95f0;

void Render_MeshKeySetHandle_releaseCache(void* p);
void Scaleform_RefCountImplCore_dtor(void* p);

struct Object_1421d5a20 {
    void* vtable;      
    void* unk08;       
    void* unk10;       
    void* unk18;       
    void* unk20;       
};

void Render_MeshProvider_KeySupport_dtor(Object_1421d5a20* object)
{
    object->vtable = &DAT_142ec96e0;
    object->unk10 = &DAT_142ec96f0;
    Render_MeshKeySetHandle_releaseCache(&object->unk18);
    object->unk10 = &DAT_142ec95f0;
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace f4m_1421d5a20

// @f4 0x1421d5a60
// Scaleform::Render::MorphInterpolator::~MorphInterpolator
namespace f4m_1421d5a70 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Render_MorphInterpolator_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1421d5a70

// @f4 0x1421d5b40
// Scaleform::Render::Scale9GridTess::~Scale9GridTess
namespace f4m_1421d5b50 {
struct Object
{
    uint8_t unknown000[0x190];
    void* unknown190;
    uint8_t unknown198[0x8];
    uint8_t unknown1a0;
    uint8_t unknown1a1[0x8f];
    void* unknown230;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Render_Scale9GridTess_dtor(Object* object)
{
    void* current = object->unknown230;
    void* head = &object->unknown1a0;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown230 = head;
        object->unknown190 = 0;
    }
    else
    {
        object->unknown230 = head;
        object->unknown190 = 0;
    }
}
}   // namespace f4m_1421d5b50

// @f4 0x1421d5bb0
// Scaleform::Render::ShapeMeshProvider::~ShapeMeshProvider   render_shapemeshprovider.h:114
namespace f4m_1421d5bc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
    void* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec95f0[];
extern unsigned char DAT_142ec96e0[];
extern unsigned char DAT_142ec96f0[];
extern unsigned char DAT_142ec97f0[];
extern unsigned char DAT_142ec9800[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Render_MeshKeySetHandle_releaseCache(void*);

void Render_ShapeMeshProvider_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ec97f0;
    apArg1->m10 = DAT_142ec9800;
    if (apArg1->m60 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m60);
    }
    if (apArg1->m58 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m58);
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m40);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m28);
    apArg1->m0 = DAT_142ec96e0;
    apArg1->m10 = DAT_142ec96f0;
    Render_MeshKeySetHandle_releaseCache(&apArg1->m18);
    apArg1->m10 = DAT_142ec95f0;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1421d5bc0

// @f4 0x1421d5c60
// Scaleform::Ptr<Scaleform::Render::MorphShapeData>::operator=   sf_refcount.h:462
namespace f4m_1421d5c70 {
// src: PC_PDB_2019 0x1421d5c70
namespace Scaleform
{
	class Unnamed_1421d5c70;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_1421d5c70>;
}
}   // namespace f4m_1421d5c70

// @f4 0x1421d5ca0
// Scaleform::Ptr<Scaleform::Render::Scale9GridInfo>::operator=   sf_refcount.h:462
namespace f4m_1421d5cb0 {
// src: PC_PDB_2019 0x1421d5cb0
namespace Scaleform
{
	class Unnamed_1421d5cb0;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_1421d5cb0>;
}
}   // namespace f4m_1421d5cb0

// @f4 0x1421d5ce0
// Scaleform::Ptr<Scaleform::Render::ShapeDataInterface>::operator=   sf_refcount.h:455
namespace f4m_1421d5cf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421d5cf0

// @f4 0x1421d5f60
// Scaleform::RefCountBase<Scaleform::Render::MorphShapeData,71>::`scalar deleting destructor'
namespace f4m_1421d5f70 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d5f70

// @f4 0x1421d5fa0
// Scaleform::RefCountBase<Scaleform::Render::MeshProvider_RCImpl,2>::`scalar deleting destructor'
namespace f4m_1421d5fb0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d5fb0

// @f4 0x1421d5fe0
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::`scalar deleting destructor'
namespace f4m_1421d5ff0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor(void*);
void Scaleform_ArrayDataBase_dtor_2(void*, int);
void Scaleform_RefCountImplCore_dtor(void*);

void* Render_ShapeDataFloatTempl_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_2(&apArg1->m30, apArg2);
    Scaleform_ArrayDataBase_dtor(&apArg1->m18);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d5ff0

// @f4 0x1421d6030
// Scaleform::Render::TransformerWrapper<Scaleform::Render::Scale9GridInfo>::`scalar deleting destructor'
namespace f4m_1421d6040 {
void op_delete(void *object);

extern void *DAT_142ec9760;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Render_TransformerWrapper_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ec9760;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1421d6040

// @f4 0x1421d6060
// Scaleform::Render::TransformerWrapper<Scaleform::Render::Matrix2x4<float> >::`scalar deleting destructor'
namespace f4m_1421d6070 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9760[];
void op_delete(Object*, unsigned char);

void* Render_TransformerWrapper_scalar_deleting_destructor_2(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec9760;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421d6070

// @f4 0x1421d6090
// Scaleform::Render::MeshProvider::`scalar deleting destructor'
namespace f4m_1421d60a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec95f0[];
void op_delete(Object*, unsigned char);

void* Render_MeshProvider_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec95f0;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421d60a0

// @f4 0x1421d60c0
// Scaleform::Render::MeshProvider_KeySupport::`scalar deleting destructor'
namespace f4m_1421d60d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct MeshProviderKeySupport;
struct Object2;

struct MeshProviderKeySupport
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec95f0[];
extern unsigned char DAT_142ec96e0[];
extern unsigned char DAT_142ec96f0[];
void* Scaleform_RefCountImplCore_dtor(void*);
void* Render_MeshKeySetHandle_releaseCache(void*, int);

// src: PC_PDB_2019 0x1421d60d0 (Scaleform::Render::MeshProvider_KeySupport vector deleting destructor)
void* MeshProviderKeySupport_VectorDeletingDestructor(MeshProviderKeySupport* self, int flags)
{
    self->m0 = DAT_142ec96e0;
    self->m10 = DAT_142ec96f0;
    Render_MeshKeySetHandle_releaseCache(&self->m18, flags);
    self->m10 = DAT_142ec95f0;
    Scaleform_RefCountImplCore_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace f4m_1421d60d0

// @f4 0x1421d6130
// Scaleform::Render::MeshProvider_RCImpl::`scalar deleting destructor'
namespace f4m_1421d6140 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec95f0[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* Render_MeshProvider_RCImpl_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m10 = DAT_142ec95f0;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d6140

// @f4 0x1421d6180
// Scaleform::Render::MorphInterpolator::`scalar deleting destructor'
namespace f4m_1421d6190 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void* Render_MorphInterpolator_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d6190

// @f4 0x1421d61e0
// Scaleform::Render::MorphShapeData::`scalar deleting destructor'
namespace f4m_1421d61f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Render_MorphShapeData_dtor(void*, int);

void* Render_MorphShapeData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Render_MorphShapeData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d61f0

// @f4 0x1421d6220
// Scaleform::Render::ShapeMeshProvider::`scalar deleting destructor'
namespace f4m_1421d6230 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Render_ShapeMeshProvider_dtor(void*, int);

void* Render_ShapeMeshProvider_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Render_ShapeMeshProvider_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d6230

// @f4 0x1421d6260
// Scaleform::Render::TransformerBase::`scalar deleting destructor'
namespace f4m_1421d6270 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9760[];
void op_delete(Object*, unsigned char);

void* Render_TransformerBase_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec9760;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421d6270

// @f4 0x1421d6290
// Scaleform::Render::MeshProvider::AddRef   render_primitive.h:177
namespace f4m_1421d62a0 {
// Empty stub: returns immediately without touching any state.
void Render_MeshProvider_AddRef() {
}
}   // namespace f4m_1421d62a0

// @f4 0x1421d62a0
// Scaleform::Render::MeshProvider_RCImpl::AddRef   render_primitive.h:241
namespace f4m_1421d62b0 {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void AddRef();
};

template <class T, int Stat>
class RefCountBase : public RefCountVImpl {
};

namespace Render {

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void AddRef() = 0;
};

class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider {
public:
    virtual void AddRef();
};

// src: PC_PDB_2019 0x1421d62b0
void MeshProvider_RCImpl::AddRef() {
    RefCountVImpl::AddRef();
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d62b0

// @f4 0x1421d62b0
// Scaleform::Render::ShapeMeshProvider::AttachShape   render_shapemeshprovider.cpp:192
namespace f4m_1421d62c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    void* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* vf14(void*, int, void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void* Scaleform_RefCountImpl_AddRef(void*, void*, void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Render_MorphShapeData_ctor(void*, void*);
void Render_ShapeMeshProvider_acquireShapeData(void*);
void* Render_ShapeMeshProvider_createMorphData(void*);

void Render_ShapeMeshProvider_AttachShape(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2, apArg3);
    }
    if (apArg1->m58 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m58);
    }
    apArg1->m58 = apArg2;
    void* value9 = apArg2;
    {
        int tmp;
        if (apArg3 != 0)
        {
            tmp = 0x47;
            void* result3 = Scaleform_Memory_pGlobalHeap->vf14(apArg1, 0x118, &tmp);
            void* value6;
            if (result3 != 0)
            {
                void* result4 = Render_MorphShapeData_ctor(result3, apArg3);
                value6 = result4;
            }
            else
            {
                value6 = 0;
            }
            if (apArg1->m60 != 0)
            {
                Scaleform_RefCountImpl_Release(apArg1->m60);
            }
            apArg1->m60 = value6;
            Render_ShapeMeshProvider_createMorphData(apArg1);
            value9 = value6;
        }
    }
    Render_ShapeMeshProvider_acquireShapeData(apArg1);
}
}   // namespace f4m_1421d62c0

// @f4 0x1421d6360
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy> >::Clear   sf_array.h:457
namespace f4m_1421d6370 {
void Scaleform_ArrayDataBase_Reserve(void* self, void* arg, uint64_t flags);

struct Container_1421d6370
{
    uint64_t unk00;   
    uint64_t count;   
    uint64_t unk10;   
};

void Scaleform_ArrayBase_Clear(Container_1421d6370* self)
{
    if (self->count > 0 && (self->unk10 & ~(uint64_t)1) > 0)
        Scaleform_ArrayDataBase_Reserve(self, self, 0);
    self->count = 0;
}
}   // namespace f4m_1421d6370

// @f4 0x1421d63b0
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,2>,Scaleform::ArrayDefaultPolicy> >::Clear   sf_array.h:457
namespace f4m_1421d63c0 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_2(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1421d63c0

// @f4 0x1421d6410
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType,Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType,2>,Scaleform::ArrayDefaultP   sf_array.h:457
namespace f4m_1421d6420 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_3(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1421d6420

// @f4 0x1421d6490
// Scaleform::ArrayStaticBuffPOD<unsigned short,72,2>::Clear   sf_arraystaticbuff.h:43
namespace f4m_1421d64a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
    uint8_t pad19[0x8f];
    void* ma8; // +0xa8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Clear(Object* apArg1)
{
    if (apArg1->ma8 != &apArg1->m18)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->ma8);
        apArg1->ma8 = &apArg1->m18;
        apArg1->m8 = 0;
        return;
    }
    apArg1->ma8 = &apArg1->m18;
    apArg1->m8 = 0;
}
}   // namespace f4m_1421d64a0

// @f4 0x1421d64f0
// Scaleform::ArrayStaticBuffPOD<unsigned int,16,2>::Clear   sf_arraystaticbuff.h:43
namespace f4m_1421d6500 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ArrayStaticBuffPOD
{
    void* pHeap;
    uint64_t Size;
    uint64_t Reserved;
    uint32_t Static[16];
    uint32_t* Data;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Clear_2(ArrayStaticBuffPOD* const object)
{
    uint32_t* current = object->Data;
    uint32_t* head = object->Static;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->Data = head;
        object->Size = 0;
    }
    else
    {
        object->Data = head;
        object->Size = 0;
    }
}
}   // namespace f4m_1421d6500

// @f4 0x1421d6550
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::VertexOutput::Fill,16,2>::Clear   sf_arraystaticbuff.h:43
namespace f4m_1421d6560 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    void* unknown018;
    uint8_t unknown020[0x1f8];
    void* unknown218;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern "C" Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Clear_3(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1421d6560

// @f4 0x1421d65b0
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType,32,2>::Clear   sf_arraystaticbuff.h:43
namespace f4m_1421d65c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
    uint8_t pad19[0x2ff];
    void* m318; // +0x318
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Clear_4(Object* apArg1)
{
    if (apArg1->m318 != &apArg1->m18)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m318);
        apArg1->m318 = &apArg1->m18;
        apArg1->m8 = 0;
        return;
    }
    apArg1->m318 = &apArg1->m18;
    apArg1->m8 = 0;
}
}   // namespace f4m_1421d65c0

// @f4 0x1421d6610
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::Clear   render_shapedatafloat.h:70
namespace f4m_1421d6620 {
namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int N, class P>
struct ArrayLH : ArrayDataBase<T, AllocatorLH<T, N>, P>
{
    void Clear() { this->ResizeNoConstruct(this, 0); }
};

template<class T, int N, class P>
struct ArrayLH_POD : ArrayDataBase<T, AllocatorLH_POD<T, N>, P>
{
    void Clear()
    {
        if (0 < this->Size && 0 < (this->Policy.Capacity >> 1))
            this->Reserve(this, 0);
        this->Size = 0;
    }
};

namespace Render {

struct FillStyleType { uint64_t Type; void* pFill; };
struct StrokeStyleType { uint64_t a; uint64_t b; };

class ShapeDataInterface
{
public:
    virtual void v00();
    virtual void v01();
    uint64_t RefCount;
};

template <class Container>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    void Clear();

    uint32_t Status;                        // 0x10
    ArrayLH<FillStyleType, 2, ArrayDefaultPolicy> Fills;     // 0x18
    ArrayLH<StrokeStyleType, 2, ArrayDefaultPolicy> Strokes; // 0x30
    Container* Data;                        // 0x48
    uint32_t StartingPos;                   // 0x50
    float StartX;                           // 0x54
    float StartY;                           // 0x58
    float LastX;                            // 0x5c
    float LastY;                            // 0x60
};

// src: PC_PDB_2019 0x1421d6620
template<>
void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::Clear()
{
    Status = 0;
    Fills.Clear();
    Strokes.Clear();
    Data->Clear();
    StartX = 0;
    StartY = 0;
    LastX = 0;
    LastY = 0;
}

}}
}   // namespace f4m_1421d6620

// @f4 0x1421d6690
// Scaleform::Render::MeshGenerator::Clear   render_tessgen.h:67
namespace f4m_1421d66a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    unsigned char m78; // +0x78
    uint8_t pad79[0x27];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x567];
    unsigned char m608; // +0x608
    uint8_t pad609[0x57];
    unsigned char m660; // +0x660
    uint8_t pad661[0xcf];
    unsigned char m730; // +0x730
    uint8_t pad731[0x29f];
    unsigned char m9d0; // +0x9d0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
};

void Render_LinearHeap_ClearAndRelease(void*);

void Render_MeshGenerator_Clear(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->ma0;
    sub->vf1();
    Object3* sub2 = (Object3*)&apArg1->m608;
    sub2->vf1();
    Object4* sub3 = (Object4*)&apArg1->m660;
    sub3->vf1();
    Object5* sub4 = (Object5*)&apArg1->m730;
    sub4->vf1();
    Object6* sub5 = (Object6*)&apArg1->m9d0;
    sub5->vf1();
    Render_LinearHeap_ClearAndRelease(apArg1);
    Render_LinearHeap_ClearAndRelease(&apArg1->m28);
    Render_LinearHeap_ClearAndRelease(&apArg1->m50);
    Render_LinearHeap_ClearAndRelease(&apArg1->m78);
}
}   // namespace f4m_1421d66a0

// @f4 0x1421d6710
// Scaleform::Render::BitSet::Clr   render_containers.h:1346
namespace f4m_1421d6720 {
struct BitSet_1421d9fd0;

struct BitSet_1421d6720 {
    uint32_t size;
    uint32_t* bits;
};
void Render_BitSet_resize(BitSet_1421d9fd0*,uint32_t);

void Render_BitSet_Clr(BitSet_1421d6720* set, uint32_t index)
{
    if (index >= set->size)
        Render_BitSet_resize((BitSet_1421d9fd0*)set, index + 1);

    uint32_t* word = &set->bits[index >> 5];
    *word &= ~(1u << (index & 0x1f));
}
}   // namespace f4m_1421d6720

// @f4 0x1421d68e0
// Scaleform::Render::Math2D::CubicCurveExtremum   render_math2d.h:456
namespace f4m_1421d68f0 {
// src: PC_PDB_2019 0x1421d68f0 (function name)
// src: PDB 1.10.155 (parameter names)
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            // The parameters (in 0 .. 1 or beyond) where the cubic curve with coordinates x1 .. x4 has its extremes along
            // that axis: the roots of its derivative. Each of t1 and t2 is -1 when there is no such root; when the curve
            // is almost quadratic, only t1 is set.
            void CubicCurveExtremum(float x1, float x2, float x3, float x4, float* t1, float* t2)
            {
                float cubic = x4 - 3 * x3 + 3 * x2 - x1;
                float square = x3 - 2 * x2 + x1;
                float linear = x2 - x1;
                float discriminant;
                float tolerance = 0.001f;
                *t1 = -1;
                *t2 = -1;

                if (fabsf(cubic) > tolerance)
                {
                    discriminant = square * square - cubic * linear;
                    if (discriminant > 0)
                    {
                        // two roots: a loop or an S
                        discriminant = sqrtf(discriminant);
                        *t1 = -(square - discriminant) / cubic;
                        *t2 = -(square + discriminant) / cubic;
                    }
                    else if (discriminant == 0)
                    {
                        *t1 = -square / cubic;
                    }
                }
                else
                {
                    if (fabsf(square) > tolerance)
                    {
                        *t1 = -linear / (2 * square);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421d68f0

// @f4 0x1421d6a10
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::CubicTo   render_shapedatafloat.h:156
namespace f4m_1421d6a20 {
struct ArrayData
{
    uint8_t* data; // +0x0
    uint64_t size; // +0x8
    uint64_t capacity; // +0x10
};

struct Encoder
{
    ArrayData* data; // +0x0
};

struct ShapeData
{
    uint8_t pad0[0x10];
    uint32_t status; // +0x10
    uint8_t pad14[0x34];
    ArrayData* Data; // +0x48
    uint32_t StartingPos; // +0x50
    float StartX; // +0x54
    float StartY; // +0x58
    float LastX; // +0x5c
    float LastY; // +0x60
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrayData*, ArrayData*, uint64_t);
extern "C" void Render_PathDataEncoder_WriteFloat(Encoder*, float);

void Render_ShapeDataFloatTempl_CubicTo(ShapeData* shape, float cx1, float cy1, float cx2, float cy2, float ax, float ay)
{
    ArrayData* data = shape->Data;
    ArrayData* __restrict rdata = data;
    Encoder encoder;
    (&encoder.data)[0] = rdata;
    uint64_t oldSize = rdata->size;
    uint64_t newSize = oldSize + 1;
    if (newSize < oldSize)
    {
        uint64_t cap = rdata->capacity >> 1;
        if (newSize >= cap)
        {
            goto reserveDone;
        }
        Scaleform_ArrayDataBase_Reserve(rdata, rdata, newSize);
    }
    else
    {
        if (newSize <= rdata->capacity)
        {
            goto reserveDone;
        }
        uint64_t grown = newSize >> 2;
        grown += newSize;
        Scaleform_ArrayDataBase_Reserve(rdata, rdata, grown);
    }
reserveDone:
    (&data->size)[0] = newSize;
    data->data[newSize - 1] = 5;
    Render_PathDataEncoder_WriteFloat(&encoder, cx1);
    Render_PathDataEncoder_WriteFloat(&encoder, cy1);
    Render_PathDataEncoder_WriteFloat(&encoder, cx2);
    Render_PathDataEncoder_WriteFloat(&encoder, cy2);
    Render_PathDataEncoder_WriteFloat(&encoder, ax);
    Render_PathDataEncoder_WriteFloat(&encoder, ay);
    shape->LastX = ax;
    shape->LastY = ay;
    shape->status = 4;
}
}   // namespace f4m_1421d6a20

// @f4 0x1421d6b40
// Scaleform::ConstructorMov<Scaleform::Render::StrokeStyleType>::Destruct   sf_allocator.h:359
namespace f4m_1421d6b50 {
// StrokeStyleType and the pointer template live in Scaleform/Render/Render_ShapeMeshProvider.h.

namespace Scaleform
{

// Releases the object it is given (Scaleform::RefCountVImpl::Release).
extern "C" void Scaleform_RefCountImpl_Release(void* self);

namespace Render
{

class ComplexFill;
class DashArray;

// Reference-counted pointer; drops its reference when destroyed.
template<class T>
class Ptr
{
    T* pObject;

public:
    Ptr() : pObject(0) { }

    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }
};

// Style of a stroked path.
struct StrokeStyleType
{
    float             Width;    // 0x00
    float             Units;    // 0x04
    unsigned int      Flags;    // 0x08
    float             Miter;    // 0x0C
    unsigned long     Color;    // 0x10
    Ptr<ComplexFill>  pFill;    // 0x18
    Ptr<DashArray>    pDashes;  // 0x20
};

} // namespace Render

// Builds and destroys array elements by moving raw memory.
template<class T>
class ConstructorMov
{
public:
    static void Destruct(T* p);
};

} // namespace Scaleform

// src: PC_PDB_2019 0x1421d6b50
template<>
void Scaleform::ConstructorMov<Scaleform::Render::StrokeStyleType>::Destruct(
    Scaleform::Render::StrokeStyleType* p)
{
    p->~StrokeStyleType();
}
}   // namespace f4m_1421d6b50

// @f4 0x1421d6b90
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::EndPath   render_shapedatafloat.h:177
namespace f4m_1421d6ba0 {
struct Object_1421d6ba0 {
    uint8_t* data;               
    uint64_t count;              
    uint64_t capacity;           
};

struct Owner_1421d6ba0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint32_t unk10;              
    uint32_t unk14;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    Object_1421d6ba0* buffer;    
};
void Scaleform_ArrayDataBase_Reserve(void*,void*,uint64_t);

void Render_ShapeDataFloatTempl_EndPath(Owner_1421d6ba0* owner)
{
    uint64_t newCount = owner->buffer->count;
    ++newCount;
    Object_1421d6ba0* buffer = owner->buffer;
    if (newCount < buffer->count) {
        if (newCount < (buffer->capacity >> 1))
            Scaleform_ArrayDataBase_Reserve((void*)buffer, (void*)buffer, newCount);
    } else {
        if (newCount > buffer->capacity)
            Scaleform_ArrayDataBase_Reserve((void*)buffer, (void*)buffer, newCount + (newCount >> 2));
    }
    buffer->count = newCount;
    buffer->data[newCount - 1] = 6;
    owner->unk10 = 5;
}
}   // namespace f4m_1421d6ba0

// @f4 0x1421d6c10
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::EndShape   render_shapedatafloat.h:185
namespace f4m_1421d6c20 {
extern "C" void Render_ShapeDataFloatTempl_EndPath(void* self);
extern "C" void Scaleform_ArrayDataBase_Reserve(void* array, void* oldData, unsigned __int64 capacity);

struct Array
{
    char* m_data;
    unsigned __int64 m_size;
    unsigned __int64 m_capacity;
};

struct Shape
{
    char m_pad10[0x10];
    unsigned int m_state;
    char m_pad48[0x34];
    Array* m_array;
};

// src: PC_PDB_2019 0x1421d6c20
void Render_ShapeDataFloatTempl_EndShape(Shape* self)
{
    unsigned int state = self->m_state;
    if (state == 6 || state == 0)
        return;
    if (state != 5)
        Render_ShapeDataFloatTempl_EndPath(self);

    unsigned __int64 size = self->m_array->m_size;
    ++size;
    Array* array = self->m_array;
    if (size < *(unsigned __int64*)((char*)array + 8))
    {
        unsigned __int64 half = array->m_capacity >> 1;
        if (size < half)
            Scaleform_ArrayDataBase_Reserve(array, array, size);
    }
    else
    {
        if (size > array->m_capacity)
        {
            unsigned __int64 capacity = size + (size >> 2);
            Scaleform_ArrayDataBase_Reserve(array, array, capacity);
        }
    }
    char* data = array->m_data;
    array->m_size = size;
    data[size - 1] = 7;
    self->m_state = 6;
}
}   // namespace f4m_1421d6c20

// @f4 0x1421d6ca0
// Scaleform::Render::MeshProvider::GetBounds   render_primitive.h:192
namespace f4m_1421d6cb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Render_MeshProvider_GetBounds(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421d6cb0

// @f4 0x1421d6f90
// Scaleform::Render::MeshProvider::GetCorrectBounds   render_primitive.h:197
namespace f4m_1421d6fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Render_MeshProvider_GetCorrectBounds(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421d6fa0

// @f4 0x1421d73c0
// Scaleform::Render::MeshProvider::GetFillCount   render_primitive.h:216
namespace f4m_1421d73d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_MeshProvider_GetFillCount();
};

int BGSActionData::Render_MeshProvider_GetFillCount() {
    return 0;
}
}   // namespace f4m_1421d73d0

// @f4 0x1421d73d0
// Scaleform::Render::ShapeMeshProvider::GetFillCount   render_shapemeshprovider.cpp:1659
namespace f4m_1421d73e0 {
struct Object_1421d73e0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t value;   
};

struct Container_1421d73e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object_1421d73e0* entries;   
};

uint32_t Render_ShapeMeshProvider_GetFillCount(Container_1421d73e0* container, uint32_t index)
{
    return container->entries[index].unk08;
}
}   // namespace f4m_1421d73e0

// @f4 0x1421d73e0
// Scaleform::Render::MeshProvider::GetFillData   render_primitive.h:220
namespace f4m_1421d73f0 {
// Empty stub: returns immediately without touching any state.
void Render_MeshProvider_GetFillData() {
}
}   // namespace f4m_1421d73f0

// @f4 0x1421d73f0
// Scaleform::Render::ShapeMeshProvider::GetFillData   render_shapemeshprovider.cpp:1668
namespace f4m_1421d7400 {
namespace Scaleform {
namespace Render {
class GradientData;
class Image;
struct VertexFormat;
extern "C" const VertexFormat Render_VertexXY16iCF32_Format;
extern "C" const VertexFormat Render_Image9GridVertex_Format;

struct ImageFillMode {
    unsigned char Mode;
    ImageFillMode(const ImageFillMode& mode) : Mode(mode.Mode) {}
};
enum FillType { Fill_Mask = 1, Fill_VColor = 3 };
enum PrimitiveFillType { PrimFill_UVTexture = 11 };
enum MeshGenFlags { MeshGen_Mask = 2, MeshGen_Scale9 = 8 };

class FillData {
    FillType Type;
    union {
        unsigned Color;
        Image* pImage;
        GradientData* pGradient;
    };

public:
    PrimitiveFillType PrimFill;
    ImageFillMode FillMode;
    const VertexFormat* pFormat;

    explicit FillData(FillType type);
    explicit FillData(GradientData* gradient);
    FillData(Image* image, ImageFillMode mode);

    FillData& operator=(const FillData& fill)
    {
        Type = fill.Type;
        Color = fill.Color;
        pImage = fill.pImage;
        pGradient = fill.pGradient;
        PrimFill = fill.PrimFill;
        FillMode = fill.FillMode;
        pFormat = fill.pFormat;
        return *this;
    }
};

enum ImageFormat : int;
template <class T> class Rect;
template <class T> class Size;
class ImageData;
class Palette;

class ImageBase {
public:
    virtual ~ImageBase();
    enum ImageType : int;
    typedef void (*CopyScanline)(unsigned char*, const unsigned char*, size_t, Palette*, void*);

    virtual void AddRef();
    virtual void Release();
    virtual ImageType GetImageType() const;
    virtual ImageFormat GetFormat() const;
    virtual Size<unsigned long> GetSize() const;
    virtual Rect<unsigned long> GetRect() const;
    virtual unsigned GetMipmapCount() const;
    virtual bool Decode(ImageData* data, CopyScanline copyScanline, void* argument) const;
    virtual Image* GetAsImage();
};

struct ComplexFill {
    char RefCountState[0x10];
    ImageBase* pImage;
    GradientData* pGradient;
    float ImageMatrix[2][4];
    ImageFillMode FillMode;
};

class RefCountVImpl {
    unsigned RefCount;
public:
    virtual ~RefCountVImpl();
};

class MeshProvider {
    char ProviderState[0x10];

public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual void GetData();
    virtual void OnEvict();
    virtual void GetIdentityBounds();
    virtual void GetBounds();
    virtual void GetCorrectBounds();
    virtual bool HitTestShape();
    virtual unsigned GetLayerCount() const;
    virtual unsigned GetFillCount(unsigned layer, unsigned flags) const;
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags);
};

class ShapeMeshProvider : public RefCountVImpl, public MeshProvider {
    struct DrawLayer {
        unsigned StartPos;
        unsigned FillToStyleTable;
        unsigned FillCount;
        unsigned StrokeStyle;
        unsigned Image9GridType;
    };

    ComplexFill* getComplexFill(unsigned layer, unsigned fill, unsigned* style) const;
    DrawLayer* DrawLayers;

public:
    virtual void GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags);
};

// src: PC_PDB_2019 0x1421d7400
void ShapeMeshProvider::GetFillData(FillData* data, unsigned layer, unsigned fill, unsigned flags)
{
    if (flags & MeshGen_Mask) {
        *data = FillData(Fill_Mask);
        data->pFormat = &Render_VertexXY16iCF32_Format;
    } else {
        ComplexFill* complex = getComplexFill(layer, fill, nullptr);
        if (complex) {
            if (complex->pGradient) {
                *data = FillData(complex->pGradient);
            } else {
                ImageBase* image = complex->pImage;
                *data = FillData(image->GetAsImage(), complex->FillMode);
                if (DrawLayers[layer].Image9GridType && (flags & MeshGen_Scale9)) {
                    data->PrimFill = PrimFill_UVTexture;
                    data->pFormat = &Render_Image9GridVertex_Format;
                }
            }
        } else {
            *data = FillData(Fill_VColor);
        }
    }
}
}
}
}   // namespace f4m_1421d7400

// @f4 0x1421d7560
// Scaleform::Render::MeshProvider::GetFillMatrix   render_primitive.h:225
namespace f4m_1421d7570 {
// Empty stub: returns immediately without touching any state.
void Render_MeshProvider_GetFillMatrix() {
}
}   // namespace f4m_1421d7570

// @f4 0x1421d7910
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetFillStyle   render_shapedatafloat.h:202
namespace f4m_1421d7920 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct FillStyleType
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* unknown008;
};

struct ShapeData
{
    uint8_t unknown000[0x18];
    FillStyleType* fills;
};

void Render_ShapeDataFloatTempl_GetFillStyle(const ShapeData* object, uint32_t index, FillStyleType* style)
{
    FillStyleType* source = &object->fills[index - 1];
    style->unknown000 = source->unknown000;
    if (source->unknown008)
        Scaleform_RefCountImpl_AddRef(source->unknown008);
    if (style->unknown008)
        Scaleform_RefCountImpl_Release(style->unknown008);
    style->unknown008 = source->unknown008;
}
}   // namespace f4m_1421d7920

// @f4 0x1421d7960
// Scaleform::Render::MorphInterpolator::GetFillStyle   render_shapemeshprovider.cpp:50
namespace f4m_1421d7970 {
struct Provider_1421d7970
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t arg, void* out) = 0;
};

struct Holder_1421d7970
{
    uint64_t unk00;
    uint64_t unk08;
    Provider_1421d7970* unk10;
};

struct Context_1421d7970
{
    uint64_t unk00;
    uint64_t unk08;
    Provider_1421d7970* unk10;
    Holder_1421d7970* unk18;
    float unk20;
};

struct ResultSlot_1421d7970
{
    uint32_t unk00;
    uint64_t unk08;
};

struct WorkState_1421d7970
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

struct QueryValue_1421d7970
{
    uint32_t unk00;
};

struct InputValue_1421d7970
{
    uint32_t unk00;
};

extern uint32_t* Render_Color_Blend(uint32_t* out, uint32_t* in, uint32_t* state, float value);
extern void Scaleform_RefCountImpl_Release(void* ptr);

void Render_MorphInterpolator_GetFillStyle(Context_1421d7970* context, uint32_t arg, ResultSlot_1421d7970* result)
{
    context->unk10->unk20(arg, result);

    if (context->unk18 != 0 && context->unk20 != 0.0f)
    {
        WorkState_1421d7970 state;
        state.unk10 = 0;

        context->unk18->unk10->unk20(arg, &state.unk08);

        if (result->unk08 == 0)
        {
            QueryValue_1421d7970 queriedValue;
            queriedValue.unk00 = state.unk08;
            InputValue_1421d7970 inputValue;
            inputValue.unk00 = result->unk00;
            result->unk00 = *Render_Color_Blend(reinterpret_cast<uint32_t*>(&state), reinterpret_cast<uint32_t*>(&inputValue), reinterpret_cast<uint32_t*>(&queriedValue), context->unk20);
        }

        if (state.unk10 != 0)
            Scaleform_RefCountImpl_Release(state.unk10);
    }
}
}   // namespace f4m_1421d7970

// @f4 0x1421d7a10
// Scaleform::Render::ShapeMeshProvider::GetFillStyle   render_shapemeshprovider.cpp:723
namespace f4m_1421d7a20 {
struct Target_1421d7a20;

struct ResultState_1421d7a20 {
    ResultState_1421d7a20() : cleanup(0) {}
    uint32_t value;                    
    uint32_t unk04;                    
    void* cleanup;                     
};

struct InnerObject_1421d7a20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void query(int index, ResultState_1421d7a20* state);
};

struct MiddleObject_1421d7a20 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    InnerObject_1421d7a20* inner;      
};

struct PrimaryObject_1421d7a20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void apply(int index, Target_1421d7a20* target, float value);
};

struct Target_1421d7a20 {
    uint32_t value;                    
    uint32_t unk04;                    
    uint64_t field08;                  
};

struct Owner_1421d7a20 {
    uint8_t unk00[0x58];               
    PrimaryObject_1421d7a20* primary;  
    MiddleObject_1421d7a20* middle;    
};

extern uint32_t* Render_Color_Blend(uint32_t* out, uint32_t* in, uint32_t* state, float value);
extern void Scaleform_RefCountImpl_Release(void* ptr);

void Render_ShapeMeshProvider_GetFillStyle(Owner_1421d7a20* owner, int index, Target_1421d7a20* target, float value)
{
    owner->primary->apply(index, target, value);

    if (owner->middle != 0 && value != 0.0f) {
        ResultState_1421d7a20 state;
        owner->middle->inner->query(index, &state);

        if (target->field08 == 0) {
            uint32_t stateValue = state.value;
            uint32_t in = target->value;
            uint32_t out;
            target->value = *Render_Color_Blend(&out, &in, &stateValue, value);
        }

        if (state.cleanup != 0)
            Scaleform_RefCountImpl_Release(state.cleanup);
    }
}
}   // namespace f4m_1421d7a20

// @f4 0x1421d7ac0
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetFillStyleCount   render_shapedatafloat.h:200
namespace f4m_1421d7ad0 {
struct Obj_1421d7ad0
{
    char pad[32];
    int f;
    int Render_ShapeDataFloatTempl_GetFillStyleCount();
};

int Obj_1421d7ad0::Render_ShapeDataFloatTempl_GetFillStyleCount()
{
    return f;
}
}   // namespace f4m_1421d7ad0

// @f4 0x1421d7ad0
// Scaleform::Render::MorphInterpolator::GetFillStyleCount   render_shapemeshprovider.cpp:38
namespace f4m_1421d7ae0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void Render_MorphInterpolator_GetFillStyleCount(Object* apArg1)
{
    apArg1->m10->vf2();
}
}   // namespace f4m_1421d7ae0

// @f4 0x1421d7ae0
// Scaleform::Render::ShapeMeshProvider::GetFillStyleCount   render_shapemeshprovider.h:145
namespace f4m_1421d7af0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void Render_ShapeMeshProvider_GetFillStyleCount(Object* apArg1)
{
    apArg1->m58->vf2();
}
}   // namespace f4m_1421d7af0

// @f4 0x1421d7af0
// Scaleform::Render::MeshProvider::GetIdentityBounds   render_primitive.h:189
namespace f4m_1421d7b00 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t Render_Matrix2x4_Identity[];

uint64_t Render_MeshProvider_GetIdentityBounds(int64_t *argument1,uint64_t argument2)
{
  ((Callback3V)(*(uint64_t *)(*argument1 + 0x30)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(Render_Matrix2x4_Identity));
  return argument2;
}
}   // namespace f4m_1421d7b00

// @f4 0x1421d7b10
// Scaleform::Render::ShapeMeshProvider::GetIdentityBounds   render_shapemeshprovider.h:123
namespace f4m_1421d7b20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object2* Render_ShapeMeshProvider_GetIdentityBounds(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m60;
    apArg2->m4 = apArg1->m64;
    apArg2->m8 = apArg1->m68;
    apArg2->mc = apArg1->m6c;
    return apArg2;
}
}   // namespace f4m_1421d7b20

// @f4 0x1421d7b30
// Scaleform::Render::Scale9GridTess::GetIndexCount   render_scale9grid.h:121
namespace f4m_1421d7b40 {
namespace Scaleform
{
namespace Render
{

struct ArrayStaticBuffPOD
{
    void *Data;
    unsigned int Size;
    unsigned int Capacity;
};

struct Scale9GridTess // src: PDB 1.10.155
{
    char Vertices[0x180];
    unsigned int VerCount;
    unsigned int Reserved;
    ArrayStaticBuffPOD Indices;

    unsigned int GetIndexCount() const; // src: PC_PDB_2019 0x1421d7b40
};

unsigned int Scale9GridTess::GetIndexCount() const // src: PC_PDB_2019 0x1421d7b40
{
    return Indices.Size;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d7b40

// @f4 0x1421d7b40
// Scaleform::Render::Scale9GridTess::GetIndices   render_scale9grid.h:122
namespace f4m_1421d7b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x230];
    void* m230; // +0x230
};


void* Render_Scale9GridTess_GetIndices(Object* apArg1)
{
    return apArg1->m230;
}
}   // namespace f4m_1421d7b50

// @f4 0x1421d7b50
// Scaleform::Render::Matrix2x4<float>::GetInverse   render_matrix2x4.h:520
namespace f4m_1421d7b60 {
void Render_Matrix2x4_SetInverse(void* self, void* arg);

struct Transform_1421d7b60 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint32_t unk10;   
    uint32_t unk14;   
    uint32_t unk18;   
    uint32_t unk1c;   
};

Transform_1421d7b60* Render_Matrix2x4_GetInverse(void* arg, Transform_1421d7b60* self)
{
    self->unk00 = 0x3f800000;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk1c = 0;
    *(uint64_t*)&self->unk14 = 0x3f800000;
    Render_Matrix2x4_SetInverse(self, arg);
    return self;
}
}   // namespace f4m_1421d7b60

// @f4 0x1421d7ba0
// Scaleform::Render::MeshProvider::GetLayerCount   render_primitive.h:207
namespace f4m_1421d7bb0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_MeshProvider_GetLayerCount()
{
    return 1;
}
}   // namespace f4m_1421d7bb0

// @f4 0x1421d7bb0
// Scaleform::Render::ShapeMeshProvider::GetLayerCount   render_shapemeshprovider.h:137
namespace f4m_1421d7bc0 {
struct Obj_1421d7bc0
{
    char pad[32];
    int f;
};

int Render_ShapeMeshProvider_GetLayerCount(Obj_1421d7bc0* p)
{
    return p->f;
}
}   // namespace f4m_1421d7bc0

// @f4 0x1421d7bc0
// Scaleform::Render::ShapeMeshProvider::GetLayerStartPos   render_shapemeshprovider.h:151
namespace f4m_1421d7bd0 {
struct Table_1421d7bd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t* rows;   
};

uint32_t Render_ShapeMeshProvider_GetLayerStartPos(Table_1421d7bd0* table, uint32_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return table->rows[scaled];
}
}   // namespace f4m_1421d7bd0

// @f4 0x1421d7bd0
// Scaleform::Render::ShapeMeshProvider::GetLayerStroke   render_shapemeshprovider.h:150
namespace f4m_1421d7be0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{
class ShapeMeshProvider
{
public:
    unsigned int Render_ShapeMeshProvider_GetLayerStroke(unsigned int layer) const;

    unsigned char unknown000[0x28];
    unsigned int* strokes;
};
}
}

unsigned int Scaleform::Render::ShapeMeshProvider::Render_ShapeMeshProvider_GetLayerStroke(unsigned int layer) const
{
    uint64_t index = (uint64_t)layer * 5;
    return strokes[index + 3];
}
}   // namespace f4m_1421d7be0

// @f4 0x1421d7be0
// Scaleform::Render::LinearHeap::GetMemoryHeap   render_containers.h:129
namespace f4m_1421d7bf0 {
struct Obj_1421d7bf0
{
    void* f;
    void* Render_LinearHeap_GetMemoryHeap();
};

void* Obj_1421d7bf0::Render_LinearHeap_GetMemoryHeap()
{
    return f;
}
}   // namespace f4m_1421d7bf0

// @f4 0x1421d7bf0
// Scaleform::Render::Renderer2DImpl::GetMeshGen   renderer2dimpl.h:86
namespace f4m_1421d7c00 {
struct Obj_1421d7c00
{
    char pad[88];
    char f;
};

void* Render_Renderer2DImpl_GetMeshGen(Obj_1421d7c00* p)
{
    return &p->f;
}
}   // namespace f4m_1421d7c00

// @f4 0x1421d7c00
// Scaleform::Render::MeshBase::GetMorphRatio   render_primitive.h:288
namespace f4m_1421d7c10 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    float m90; // +0x90
};


float Render_MeshBase_GetMorphRatio(Object* apArg1)
{
    return apArg1->m90;
}
}   // namespace f4m_1421d7c10

// @f4 0x1421d7c10
// Scaleform::Render::VertexPath::GetNumVertices   render_tessdefs.h:142
namespace f4m_1421d7c20 {
// Render_VertexPath_GetNumVertices: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Render_VertexPath_GetNumVertices(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421d7c20

// @f4 0x1421d7c20
// Scaleform::Render::StrokeSorter::GetPathCount   render_stroker.h:385
namespace f4m_1421d7c30 {
// src: PC_PDB_2019 0x1421d7c30

namespace Scaleform
{
    namespace Render
    {
        // The header of a paged array: the page table, the element count and the capacity.
        struct PagedArray
        {
            void** m_pPageTable;
            unsigned int Size;
            unsigned int Capacity;
        };

        // The stroke sorter's path arrays; only the output path count is read here.
        class StrokeSorter
        {
        public:
            unsigned int GetPathCount() const;

        private:
            uint8_t m_reserved[0xa0];
            PagedArray OutPaths;
        };

        // src: PC_PDB_2019 0x1421d7c30
        unsigned int StrokeSorter::GetPathCount() const
        {
            return OutPaths.Size;
        }
    }
}
}   // namespace f4m_1421d7c30

// @f4 0x1421d7c30
// Scaleform::Ptr<Scaleform::Render::ComplexFill>::GetPtr   sf_refcount.h:530
namespace f4m_1421d7c40 {
struct Obj_1421d7c40
{
    void* f;
    void* Scaleform_Ptr_GetPtr();
};

void* Obj_1421d7c40::Scaleform_Ptr_GetPtr()
{
    return f;
}
}   // namespace f4m_1421d7c40

// @f4 0x1421d7c40
// Scaleform::Ptr<Scaleform::Render::DashArray>::GetPtr   sf_refcount.h:530
namespace f4m_1421d7c50 {
struct Obj_1421d7c50
{
    void* f;
    void* Scaleform_Ptr_GetPtr_2();
};

void* Obj_1421d7c50::Scaleform_Ptr_GetPtr_2()
{
    return f;
}
}   // namespace f4m_1421d7c50

// @f4 0x1421d7c50
// Scaleform::Ptr<Scaleform::Render::MorphShapeData>::GetPtr   sf_refcount.h:530
namespace f4m_1421d7c60 {
struct Obj_1421d7c60
{
    void* f;
    void* Scaleform_Ptr_GetPtr_3();
};

void* Obj_1421d7c60::Scaleform_Ptr_GetPtr_3()
{
    return f;
}
}   // namespace f4m_1421d7c60

// @f4 0x1421d7c60
// Scaleform::Ptr<Scaleform::Render::GradientData>::GetPtr   sf_refcount.h:530
namespace f4m_1421d7c70 {
struct Obj_1421d7c70
{
    void* f;
    void* Scaleform_Ptr_GetPtr_4();
};

void* Obj_1421d7c70::Scaleform_Ptr_GetPtr_4()
{
    return f;
}
}   // namespace f4m_1421d7c70

// @f4 0x1421d7c70
// Scaleform::Ptr<Scaleform::Render::Image>::GetPtr   sf_refcount.h:530
namespace f4m_1421d7c80 {
struct Obj_1421d7c80
{
    void* f;
    void* Scaleform_Ptr_GetPtr_5();
};

void* Obj_1421d7c80::Scaleform_Ptr_GetPtr_5()
{
    return f;
}
}   // namespace f4m_1421d7c80

// @f4 0x1421d7c80
// Scaleform::Render::MeshBase::GetRenderer   render_primitive.h:286
namespace f4m_1421d7c90 {
struct Obj_1421d7c90
{
    char pad[80];
    __int64 f;
};

__int64 Render_MeshBase_GetRenderer(Obj_1421d7c90* p)
{
    return p->f;
}
}   // namespace f4m_1421d7c90

// @f4 0x1421d7c90
// Scaleform::Render::MeshBase::GetScale9Grid   render_primitive.h:292
namespace f4m_1421d7ca0 {
struct Record_1421d7ca0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 value;
};
unsigned __int64 Render_MeshBase_GetScale9Grid(const Record_1421d7ca0* record)
{
    return record->value;
}
}   // namespace f4m_1421d7ca0

// @f4 0x1421d7ca0
// Scaleform::Render::Matrix2x4<float>::GetScale   render_matrix2x4.h:1021
namespace f4m_1421d7cb0 {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
};

void sqrtf_f(float, float, float, float);

void Render_Matrix2x4_GetScale(Object* apArg1)
{
    sqrtf_f((((apArg1->m14 * 0.70710677f) + (apArg1->m10 * 0.70710677f)) * ((apArg1->m14 * 0.70710677f) + (apArg1->m10 * 0.70710677f))) + (((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)) * ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f))), apArg1->m10 * 0.70710677f, 0.70710677f, ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)) * ((apArg1->m4 * 0.70710677f) + (apArg1->m0 * 0.70710677f)));
}
}   // namespace f4m_1421d7cb0

// @f4 0x1421d7cf0
// Scaleform::Render::TransformerWrapper<Scaleform::Render::Scale9GridInfo>::GetScale   render_shapemeshprovider.h:58
namespace f4m_1421d7d00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Render_Scale9GridInfo_GetScale(void*);

void Render_TransformerWrapper_GetScale(Object* apArg1)
{
    Render_Scale9GridInfo_GetScale(apArg1->m8);
}
}   // namespace f4m_1421d7d00

// @f4 0x1421d7d00
// Scaleform::Render::TransformerWrapper<Scaleform::Render::Matrix2x4<float> >::GetScale   render_shapemeshprovider.h:58
namespace f4m_1421d7d10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
};

void sqrtf_f(float, float, float, float);

void Render_TransformerWrapper_GetScale_2(Object* apArg1)
{
    sqrtf_f((((apArg1->m8->m14 * 0.70710677f) + (apArg1->m8->m10 * 0.70710677f)) * ((apArg1->m8->m14 * 0.70710677f) + (apArg1->m8->m10 * 0.70710677f))) + (((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)) * ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f))), apArg1->m8->m10 * 0.70710677f, 0.70710677f, ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)) * ((apArg1->m8->m4 * 0.70710677f) + (apArg1->m8->m0 * 0.70710677f)));
}
}   // namespace f4m_1421d7d10

// @f4 0x1421d7d50
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_1421d7d60 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize()
{
    return form;
}
}   // namespace f4m_1421d7d60

// @f4 0x1421d7d60
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,2>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_1421d7d70 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_2()
{
    return form;
}
}   // namespace f4m_1421d7d70

// @f4 0x1421d7d70
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType,Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType,2>,Scaleform::ArrayDefaultP   sf_array.h:451
namespace f4m_1421d7d80 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_3();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_3()
{
    return form;
}
}   // namespace f4m_1421d7d80

// @f4 0x1421d7d80
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>::GetSize   render_containers.h:220
namespace f4m_1421d7d90 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Render_ArrayPaged_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Render_ArrayPaged_GetSize()
{
    return form;
}
}   // namespace f4m_1421d7d90

// @f4 0x1421d7d90
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType,4,16>::GetSize   render_containers.h:220
namespace f4m_1421d7da0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Render_ArrayPaged_GetSize_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Render_ArrayPaged_GetSize_2()
{
    return form;
}
}   // namespace f4m_1421d7da0

// @f4 0x1421d7da0
// Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic,4,16>::GetSize   render_containers.h:220
namespace f4m_1421d7db0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Render_ArrayPaged_GetSize_3();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Render_ArrayPaged_GetSize_3()
{
    return form;
}
}   // namespace f4m_1421d7db0

// @f4 0x1421d7db0
// Scaleform::ArrayStaticBuffPOD<unsigned short,72,2>::GetSize   sf_arraystaticbuff.h:74
namespace f4m_1421d7dc0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayStaticBuffPOD_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayStaticBuffPOD_GetSize()
{
    return form;
}
}   // namespace f4m_1421d7dc0

// @f4 0x1421d7dc0
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::VertexOutput::Fill,16,2>::GetSize   sf_arraystaticbuff.h:74
namespace f4m_1421d7dd0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayStaticBuffPOD_GetSize_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayStaticBuffPOD_GetSize_2()
{
    return form;
}
}   // namespace f4m_1421d7dd0

// @f4 0x1421d7dd0
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType,32,2>::GetSize   sf_arraystaticbuff.h:74
namespace f4m_1421d7de0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayStaticBuffPOD_GetSize_3();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayStaticBuffPOD_GetSize_3()
{
    return form;
}
}   // namespace f4m_1421d7de0

// @f4 0x1421d7de0
// Scaleform::Render::Tessellator::GetSrcVertexCount   render_tessellator.h:298
namespace f4m_1421d7df0 {
struct Obj_1421d7df0
{
    char pad[120];
    int f;
};

int Render_Tessellator_GetSrcVertexCount(Obj_1421d7df0* p)
{
    return p->f;
}
}   // namespace f4m_1421d7df0

// @f4 0x1421d7df0
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetStartingPos   render_shapedatafloat.h:204
namespace f4m_1421d7e00 {
struct Obj_1421d7e00
{
    char pad[80];
    int f;
    int Render_ShapeDataFloatTempl_GetStartingPos();
};

int Obj_1421d7e00::Render_ShapeDataFloatTempl_GetStartingPos()
{
    return f;
}
}   // namespace f4m_1421d7e00

// @f4 0x1421d7eb0
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetStrokeStyle   render_shapedatafloat.h:203
namespace f4m_1421d7ec0 {
// src: PC_PDB_2019 0x1421d7ec0
// Scaleform::Render::ShapeDataFloatTempl<
//     Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle
// Copies the indexed stroke style into the caller's slot.

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int N, class Policy>
class Array
{
};

template <class T, int N, class Policy>
class ArrayLH_POD
{
public:
	T* m_pData;        // 0x0
	int m_size;        // 0x8
	int m_capacity;    // 0xc
	int m_allocFlags;  // 0x10
};

namespace Render
{

class FillStyleType
{
};

struct StrokeStyleType
{
public:
	StrokeStyleType& operator=(StrokeStyleType const& other);

	char m_data[40];
};

// Shared state of a shape data object.
class ShapeDataInterface
{
public:
	virtual ~ShapeDataInterface();

	int m_refCount;   // 0x8
	int m_flags;      // 0xc
};

template <class T>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
	virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const;

	int Status;                                                                 // 0x10
	Scaleform::ArrayLH_POD<FillStyleType, 2, Scaleform::ArrayDefaultPolicy> Fills;  // 0x18
	Scaleform::ArrayLH_POD<StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> Strokes;  // 0x30
};

template <class T>
void ShapeDataFloatTempl<T>::GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const
{
	*p = Strokes.m_pData[idx - 1];
}

}   // namespace Render
}   // namespace Scaleform

template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int idx, Scaleform::Render::StrokeStyleType* p) const;
}   // namespace f4m_1421d7ec0

// @f4 0x1421d8090
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetStrokeStyleCount   render_shapedatafloat.h:201
namespace f4m_1421d80a0 {
struct Obj_1421d80a0
{
    char pad[56];
    int f;
    int Render_ShapeDataFloatTempl_GetStrokeStyleCount();
};

int Obj_1421d80a0::Render_ShapeDataFloatTempl_GetStrokeStyleCount()
{
    return f;
}
}   // namespace f4m_1421d80a0

// @f4 0x1421d80a0
// Scaleform::Render::MorphInterpolator::GetStrokeStyleCount   render_shapemeshprovider.cpp:44
namespace f4m_1421d80b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void Render_MorphInterpolator_GetStrokeStyleCount(Object* apArg1)
{
    apArg1->m10->vf3();
}
}   // namespace f4m_1421d80b0

// @f4 0x1421d80b0
// Scaleform::Render::ShapeMeshProvider::GetStrokeStyleCount   render_shapemeshprovider.h:146
namespace f4m_1421d80c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void Render_ShapeMeshProvider_GetStrokeStyleCount(Object* apArg1)
{
    apArg1->m58->vf3();
}
}   // namespace f4m_1421d80c0

// @f4 0x1421d80c0
// Scaleform::Render::ShapeMeshProvider::GetStyleByFillIdx   render_shapemeshprovider.h:154
namespace f4m_1421d80d0 {
uint32_t Render_ShapeMeshProvider_GetStyleByFillIdx(int64_t argument1,uint64_t argument2,int argument3)
{
  return *(uint32_t *)
          (*(int64_t *)(argument1 + 0x40) +
          (uint64_t)
          (uint32_t)(*(int *)(*(int64_t *)(argument1 + 0x28) + 4 + (argument2 & 0xffffffff) * 0x14) +
                argument3) * 4);
}
}   // namespace f4m_1421d80d0

// @f4 0x1421d80e0
// Scaleform::Render::StrokeSorter::GetVertex   render_stroker.h:400
namespace f4m_1421d80f0 {
namespace Scaleform {
namespace Render {
template <class T, unsigned PageShift, unsigned InitialPageCount>
class ArrayPaged {
public:
    const T& operator[](size_t index) const
    {
        return Pages[index >> PageShift][index & ((1u << PageShift) - 1)];
    }

private:
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

class StrokeSorter {
public:
    struct VertexType {
        float x;
        float y;
        unsigned int Dist;
        unsigned int SegType;
    };

    const VertexType& GetVertex(unsigned int pathIdx, unsigned int vertexIdx) const;

private:
    struct PathType {
        unsigned int Start;
        unsigned int CountAndFlags;

        unsigned int GetCount() const { return CountAndFlags & 0x0fffffffu; }
    };

    unsigned char sourceGeometry[0x78];
    ArrayPaged<VertexType, 4, 16> OutVertices;
    ArrayPaged<PathType, 4, 16> OutPaths;
};

// src: PC_PDB_2019 0x1421d80f0
const StrokeSorter::VertexType& StrokeSorter::GetVertex(unsigned int pathIdx,
                                                       unsigned int vertexIdx) const
{
    const PathType& path = OutPaths[pathIdx];
    const unsigned int count = path.GetCount();
    if (vertexIdx >= count)
        vertexIdx -= count;
    return OutVertices[path.Start + vertexIdx];
}
}
}
}   // namespace f4m_1421d80f0

// @f4 0x1421d8130
// Scaleform::Render::VertexPath::GetVertex   render_tessdefs.h:143
namespace f4m_1421d8140 {
int64_t Render_VertexPath_GetVertex(int64_t argument1,uint32_t argument2)
{
  return *(int64_t *)(*(int64_t *)(argument1 + 0x28) + (uint64_t)(argument2 >> 4) * 8) +
         (uint64_t)(argument2 & 0xf) * 8;
}
}   // namespace f4m_1421d8140

// @f4 0x1421d8150
// Scaleform::Render::Scale9GridTess::GetVertexCount   render_scale9grid.h:119
namespace f4m_1421d8160 {
// src: PC_PDB_2019 0x1421d8160

namespace Scaleform
{
    namespace Render
    {
        // The nine-grid tessellator; only the vertex count is read here.
        class Scale9GridTess
        {
        public:
            unsigned int GetVertexCount() const;

        private:
            uint8_t m_vertices[0x180];
            unsigned int VerCount;
        };

        // src: PC_PDB_2019 0x1421d8160
        unsigned int Scale9GridTess::GetVertexCount() const
        {
            return VerCount;
        }
    }
}
}   // namespace f4m_1421d8160

// @f4 0x1421d8160
// Scaleform::Render::StrokeSorter::GetVertexCount   render_stroker.h:395
namespace f4m_1421d8170 {
uint32_t Render_StrokeSorter_GetVertexCount(int64_t argument1,uint32_t argument2)
{
  return *(uint32_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0xc0) + (uint64_t)(argument2 >> 4) * 8) + 4
                  + (uint64_t)(argument2 & 0xf) * 8) & 0xfffffff;
}
}   // namespace f4m_1421d8170

// @f4 0x1421d8190
// Scaleform::Render::Scale9GridTess::GetVertices   render_scale9grid.h:120
namespace f4m_1421d81a0 {
// src: PC_PDB_2019 0x1421d81a0

namespace Scaleform { namespace Render {

struct Image9GridVertex
{
    float x;
    float y;
    float u;
    float v;
};

struct Scale9GridTess
{
    Image9GridVertex Vertices[24];  // 0x000, 384 bytes
    unsigned int VerCount;          // 0x180
    unsigned int unk184;            // 0x184
    unsigned short Indices[72];     // 0x188
    unsigned int unk230;            // 0x230
    unsigned int unk234;            // 0x234
    unsigned int unk238;            // 0x238

    Image9GridVertex* Render_Scale9GridTess_GetVertices();
};

Image9GridVertex* Scale9GridTess::Render_Scale9GridTess_GetVertices()
{
    return &Vertices[0];
}

} }
}   // namespace f4m_1421d81a0

// @f4 0x1421d81a0
// Scaleform::Render::MeshBase::GetViewMatrix   render_primitive.h:287
namespace f4m_1421d81b0 {
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4 { public: T data[2][4]; };
class MeshBase { public: unsigned __int64 prefix[14]; Matrix2x4<float> ViewMatrix; const Matrix2x4<float>& GetViewMatrix() const; };
// src: PC_PDB_2019 0x1421d81b0
const Matrix2x4<float>& MeshBase::GetViewMatrix() const { return ViewMatrix; }
} }
}   // namespace f4m_1421d81b0

// @f4 0x1421d81b0
// Scaleform::Render::ImageFillMode::GetWrapMode   render_image.h:1837
namespace f4m_1421d81c0 {
// src: PC_PDB_2019 0x1421d81c0

namespace Scaleform
{
namespace Render
{

enum WrapMode
{
    WrapMode_Stretch = 0,
    WrapMode_Repeat  = 1
};

struct ImageFillMode
{
    WrapMode GetWrapMode() const;

    unsigned char Fill;   // 0x00
};

WrapMode ImageFillMode::GetWrapMode() const
{
    return (WrapMode)(Fill & WrapMode_Repeat);
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_1421d81c0

// @f4 0x1421d81c0
// Scaleform::Render::TransformerWrapper<Scaleform::Render::Scale9GridInfo>::GetXScale   render_shapemeshprovider.h:59
namespace f4m_1421d81d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Render_Scale9GridInfo_GetXScale(void*);

void Render_TransformerWrapper_GetXScale(Object* apArg1)
{
    Render_Scale9GridInfo_GetXScale(apArg1->m8);
}
}   // namespace f4m_1421d81d0

// @f4 0x1421d81d0
// Scaleform::Render::TransformerWrapper<Scaleform::Render::Matrix2x4<float> >::GetXScale   render_shapemeshprovider.h:59
namespace f4m_1421d81e0 {
struct Vec2Holder_1421d81e0
{
    float x;
    float y;
    float z;
    float w;
    float v;
};

struct Holder_1421d81e0
{
    void* unk00;
    Vec2Holder_1421d81e0* vec;
};

float Render_TransformerWrapper_GetXScale_2(Holder_1421d81e0* holder)
{
    Vec2Holder_1421d81e0* v = holder->vec;
    return sqrtf(v->x * v->x + v->v * v->v);
}
}   // namespace f4m_1421d81e0

// @f4 0x1421d81f0
// Scaleform::Render::TransformerWrapper<Scaleform::Render::Scale9GridInfo>::GetYScale   render_shapemeshprovider.h:60
namespace f4m_1421d8200 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Render_Scale9GridInfo_GetYScale(void*);

void Render_TransformerWrapper_GetYScale(Object* apArg1)
{
    Render_Scale9GridInfo_GetYScale(apArg1->m8);
}
}   // namespace f4m_1421d8200

// @f4 0x1421d8200
// Scaleform::Render::TransformerWrapper<Scaleform::Render::Matrix2x4<float> >::GetYScale   render_shapemeshprovider.h:60
namespace f4m_1421d8210 {
struct Vec2Holder_1421d8210
{
    float unk00;    
    float x;        
    float unk08;    
    float unk0c;    
    float unk10;    
    float y;        
};

struct Holder_1421d8210
{
    void* unk00;                    
    Vec2Holder_1421d8210* vec;      
};

float Render_TransformerWrapper_GetYScale_2(Holder_1421d8210* holder)
{
    Vec2Holder_1421d8210* vec = holder->vec;
    return sqrtf(vec->x * vec->x + vec->y * vec->y);
}
}   // namespace f4m_1421d8210

// @f4 0x1421d8220
// Scaleform::Render::MeshProvider::HitTestShape   render_primitive.h:203
namespace f4m_1421d8230 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_MeshProvider_HitTestShape()
{
    return false;
}
}   // namespace f4m_1421d8230

// @f4 0x1421d8230
// Scaleform::Render::ShapeMeshProvider::HitTestShape   render_shapemeshprovider.cpp:1843
namespace f4m_1421d8240 {
extern float DAT_142c48d60;
extern uint64_t DAT_142ec9928;
extern uint64_t DAT_142ec9950;
extern uint64_t DAT_142ec9760;

struct ShapeData_1421d8240 {
    virtual uint32_t unk00();
    virtual uint32_t unk08();
    virtual uint32_t unk10();
    virtual uint32_t unk18();
    virtual uint32_t unk20();
    virtual uint32_t unk28();
    virtual uint32_t readPos(void* matrix);
};

struct Provider_1421d8240 {
    uint8_t unk00[0x58];                       
    ShapeData_1421d8240* shapeData;            
    void* morphData;                           
    bool HitTestShape(void* matrix, float x, float y, float morphRatio, void* gen, const void* tol, void* s9g) const;
};

struct ShapePosInfo_1421d8240 {
    uint32_t value;                            
    uint32_t unk04;                            
    uint32_t unk08;                            
    uint32_t unk0c;                            
    uint32_t unk10;                            
    uint32_t unk14;                            
    uint32_t unk18;                            
    uint32_t unk1c;                            
    uint32_t unk20;                            
    uint32_t unk24;                            
    uint32_t unk28;                            
    uint32_t unk2c;                            
};

struct Transformer_1421d8240 {
    virtual uint32_t unk00();
    virtual uint32_t unk08();
    virtual uint32_t unk10();
    virtual uint32_t hasStrokes();
    virtual uint32_t unk20();
    virtual uint32_t unk28();
    virtual void unk30();
    virtual void generateStrokes();
    uint8_t unk08_data[8];                     
    void* firstRef;                            
    void* secondRef;                           
};

struct MorphHolder_1421d8240 {
    float tolerance;                           
    uint8_t flag;                              
    uint8_t unk05[0x0b];                       
    uint8_t transformerStorage[0x20];          
    uint8_t scale9Storage[0x80];               
};

struct ShapeProxy_1421d8240 {
    uint64_t tag;                              
    void* data;                                
};

void Render_MorphInterpolator_ctor(Transformer_1421d8240* transformer, ShapeData_1421d8240* shape,
                   void* morph, float morphRatio, const ShapePosInfo_1421d8240* pos);
bool Scaleform_Render_HitTestFill(Transformer_1421d8240* transformer, ShapeProxy_1421d8240* proxy,
                   float x, float y);
bool Scaleform_Render_HitTestShapeStrokes(Transformer_1421d8240* transformer, ShapeProxy_1421d8240* proxy,
                   float x, float y, void* gen, const void* tol);
bool Scaleform_Render_HitTestFill_2(Transformer_1421d8240* transformer, void* matrix, float x, float y);
void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_RefCountImplCore_dtor(void* object);

// src: PC_PDB_2019 0x1421d8240
// Scaleform::Render::ShapeMeshProvider::HitTestShape (class modeled as Provider_1421d8240)
bool Provider_1421d8240::HitTestShape(void* matrix, float x, float y,
                   float morphRatio, void* gen, const void* tol, void* s9g) const
{
    Provider_1421d8240* self = const_cast<Provider_1421d8240*>(this);
    uint32_t position = self->shapeData->readPos(matrix);

    MorphHolder_1421d8240 holder;
    holder.tolerance = DAT_142c48d60;
    Transformer_1421d8240* transformer =
        reinterpret_cast<Transformer_1421d8240*>(holder.transformerStorage);

    ShapePosInfo_1421d8240 pos;
    pos.value = position;
    pos.unk04 = 0;
    pos.unk08 = 0;
    pos.unk0c = 0;
    pos.unk10 = 0;
    pos.unk14 = 0;
    pos.unk18 = 0;
    pos.unk1c = 0;
    pos.unk20 = 0;
    pos.unk24 = 0;
    pos.unk28 = 0;
    pos.unk2c = 0;
    holder.flag = 0;

    Render_MorphInterpolator_ctor(transformer, self->shapeData, self->morphData, morphRatio, &pos);

    ShapeProxy_1421d8240 regular = { (uint64_t)&DAT_142ec9928, 0 };
    ShapeProxy_1421d8240 morphed = { (uint64_t)&DAT_142ec9950, 0 };
    ShapeProxy_1421d8240* chosen;
    if (s9g) {
        morphed.data = s9g;
        chosen = &morphed;
    } else {
        regular.data = matrix;
        chosen = &regular;
    }

    bool result;
    if (gen) {
        if (Scaleform_Render_HitTestFill(transformer, chosen, x, y))
            result = true;
        else if (transformer->hasStrokes()) {
            transformer->generateStrokes();
            result = Scaleform_Render_HitTestShapeStrokes(transformer, chosen, x, y, gen, tol);
        } else {
            result = false;
        }
    } else {
        result = Scaleform_Render_HitTestFill_2(transformer, matrix, x, y);
    }

    morphed.tag = (uint64_t)&DAT_142ec9760;
    regular.tag = (uint64_t)&DAT_142ec9760;
    if (transformer->secondRef)
        Scaleform_RefCountImpl_Release(transformer->secondRef);
    if (transformer->firstRef)
        Scaleform_RefCountImpl_Release(transformer->firstRef);
    Scaleform_RefCountImplCore_dtor(transformer);
    return result;
}
}   // namespace f4m_1421d8240

// @f4 0x1421d83e0
// Scaleform::Render::ShapeMeshProvider::HitTestShape   render_shapemeshprovider.h:130
namespace f4m_1421d83f0 {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix2x4
    {
    public:
        T M[2][4];
    };

    typedef Matrix2x4<float> Matrix2F;

    struct StrokeGenerator;
    struct ToleranceParams;
    struct Scale9GridInfo;

    class MeshProvider
    {
    public:
        virtual ~MeshProvider();

        volatile int RefCount;
    };

    class ShapeHitTester
    {
    public:
        virtual bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                  StrokeGenerator* gen, const ToleranceParams* tol) const = 0;
    };

    class MeshProvider_KeySupport : public MeshProvider, public ShapeHitTester
    {
    public:
        uint64_t unk18;
        uint64_t unk20;
    };

    class ShapeMeshProvider : public MeshProvider_KeySupport
    {
    public:
        virtual bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                  StrokeGenerator* gen, const ToleranceParams* tol) const;

        bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                          StrokeGenerator* gen, const ToleranceParams* tol, Scale9GridInfo* s9g) const;
    };

    // The hit test without a scale-9 grid.
    // src: PC_PDB_2019 0x1421d83f0
    bool ShapeMeshProvider::HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                         StrokeGenerator* gen, const ToleranceParams* tol) const
    {
        return HitTestShape(m, x, y, morphRatio, gen, tol, 0);
    }
} }
}   // namespace f4m_1421d83f0

// @f4 0x1421d8420
// Scaleform::Render::Matrix2x4<float>::IsFreeRotation   render_matrix2x4.h:711
namespace f4m_1421d8430 {
namespace Scaleform {
namespace Render {

template <class T>
struct Matrix2x4Data
{
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    bool IsFreeRotation(T epsilon) const;
};

template <class T>
struct Point
{
    T x, y;
};

template <class T>
inline T Abs(T v) { return (T)fabs(v); }

// src: PC_PDB_2019 0x1421d8430
template <>
bool Matrix2x4<float>::IsFreeRotation(float epsilon) const
{
    Point<float> p;
    p.x = M[0][1] * 0.0f + M[0][0] + 0.0f;
    p.y = M[1][1] * 0.0f + M[1][0] + 0.0f;
    return Abs(p.x) > epsilon && Abs(p.y) > epsilon;
}
}
}
}   // namespace f4m_1421d8430

// @f4 0x1421d8480
// Scaleform::ConstructorMov<Scaleform::Render::StrokeStyleType>::IsMovable   sf_allocator.h:381
namespace f4m_1421d8490 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable()
{
    return true;
}
}   // namespace f4m_1421d8490

// @f4 0x1421d8490
// Scaleform::ConstructorPOD<Scaleform::Render::ShapeMeshProvider::DrawLayerType>::IsMovable   sf_allocator.h:308
namespace f4m_1421d84a0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorPOD_IsMovable()
{
    return true;
}
}   // namespace f4m_1421d84a0

// @f4 0x1421d84a0
// Scaleform::Render::MeshProvider::IsValid   render_primitive.h:231
namespace f4m_1421d84b0 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_MeshProvider_IsValid()
{
    return true;
}
}   // namespace f4m_1421d84b0

// @f4 0x1421d84b0
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::LineTo   render_shapedatafloat.h:132
namespace f4m_1421d84c0 {
struct ArrayData
{
    uint8_t* data;
    uint64_t size;
    uint64_t capacity;
};

struct Encoder
{
    ArrayData* data;
};

struct ShapeData
{
    uint8_t pad0[0x10];
    uint32_t status;
    uint8_t pad14[0x34];
    ArrayData* Data;
    uint32_t StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrayData*, ArrayData*, uint64_t);
extern "C" void Render_PathDataEncoder_WriteFloat(Encoder*, float);

void Render_ShapeDataFloatTempl_LineTo(ShapeData* shape, float x, float y)
{
    ArrayData* data = shape->Data;
    ArrayData* __restrict rdata = data;
    Encoder encoder;
    (&encoder.data)[0] = rdata;
    uint64_t oldSize = rdata->size;
    uint64_t newSize = oldSize + 1;
    if (newSize < oldSize)
    {
        uint64_t cap = rdata->capacity >> 1;
        if (newSize >= cap)
        {
            goto reserveDone;
        }
        Scaleform_ArrayDataBase_Reserve(rdata, rdata, newSize);
    }
    else
    {
        if (newSize <= rdata->capacity)
        {
            goto reserveDone;
        }
        uint64_t grown = newSize >> 2;
        grown += newSize;
        Scaleform_ArrayDataBase_Reserve(rdata, rdata, grown);
    }
reserveDone:
    uint8_t* bytes = data->data;
    (&data->size)[0] = newSize;
    bytes[newSize - 1] = 3;
    Render_PathDataEncoder_WriteFloat(&encoder, x);
    Render_PathDataEncoder_WriteFloat(&encoder, y);
    shape->status = 4;
    shape->LastX = x;
    shape->LastY = y;
}
}   // namespace f4m_1421d84c0

// @f4 0x1421d8570
// Scaleform::Log::LogWarning   sf_log.h:200
namespace f4m_1421d8580 {
struct LogInfo
{
    uint32_t unknown000;
};

struct Logger
{
    virtual void unknown000();
    virtual void unknown008(LogInfo* info, const char* format, va_list args);
};

void Scaleform_Log_LogWarning(Logger* object, const char* format, ...)
{
    LogInfo info;
    info.unknown000 = 0x21000;
    va_list args;
    va_start(args, format);
    object->unknown008(&info, format, args);
}
}   // namespace f4m_1421d8580

// @f4 0x1421d85b0
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::MoveTo   render_shapedatafloat.h:120
namespace f4m_1421d85c0 {
// src: PC_PDB_2019 0x1421d85c0 (function name)
// src: PDB 1.10.155 (class, struct and member names and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        size_t GetCapacity() const { return Capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, allocator of plain-data elements)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
        static void Construct(T* dest, const T& source) { *dest = source; }
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy; Reserve is a kept out-of-line copy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, PushBack)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef T ValueType;

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, PushBack)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        void PushBack(const typename ArrayDataT::ValueType& val) { Data.PushBack(val); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, member Data; WriteFloat is a kept out-of-line copy)
        template <class ContT>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(ContT& data) : Data(&data) {}

            void WriteChar(char v) { Data->PushBack(unsigned char(v)); }
            void WriteFloat(float v)
            {
                const unsigned char* p = (const unsigned char*)&v;
                Data->PushBack(p[0]);
                Data->PushBack(p[1]);
                Data->PushBack(p[2]);
                Data->PushBack(p[3]);
            }

        private:
            ContT* Data;
        };

        // src: PDB 1.10.155 (class template, members Status, Data, StartX, StartY, LastX, LastY; gaps named by offset)
        template <class ContT>
        class ShapeDataFloatTempl
        {
            enum DataStatus
            {
                Status_MoveTo = 3
            };

            enum DataTags
            {
                Tag_MoveTo = 2
            };

        public:
            void MoveTo(float x, float y);

            unsigned char unknown000[0x10];
            DataStatus Status;
            unsigned char unknown014[0x34];
            ContT* Data;
            unsigned char unknown050[4];
            float StartX, StartY;
            float LastX, LastY;
        };

        template <>
        void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::MoveTo(float x, float y)
        {
            PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(*Data);
            encoder.WriteChar(Tag_MoveTo);
            encoder.WriteFloat(x);
            encoder.WriteFloat(y);
            Status = Status_MoveTo;
            StartX = x; StartY = y;
            LastX = x; LastY = y;
        }
    }
}
}   // namespace f4m_1421d85c0

// @f4 0x1421d8670
// Scaleform::Render::MeshProvider::OnEvict   render_primitive.h:184
namespace f4m_1421d8680 {
// Empty stub: returns immediately without touching any state.
void Render_MeshProvider_OnEvict() {
}
}   // namespace f4m_1421d8680

// @f4 0x1421d8680
// Scaleform::Render::ShapeMeshProvider::OnEvict   render_shapemeshprovider.h:122
namespace f4m_1421d8690 {
// Empty stub: returns immediately without touching any state.
void Render_ShapeMeshProvider_OnEvict() {
}
}   // namespace f4m_1421d8690

// @f4 0x1421d8690
// Scaleform::Render::Math2D::PointOnCubicCurve   render_math2d.h:430
namespace f4m_1421d86a0 {
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float t, float* x, float* y);
        }
    }
}

// The point at parameter t on the cubic curve (de Casteljau).
// src: PC_PDB_2019 0x1421d86a0
void Scaleform::Render::Math2D::PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float t, float* x, float* y)
{
    float x12 = x1 + t * (x2 - x1);
    float y12 = y1 + t * (y2 - y1);
    float x23 = x2 + t * (x3 - x2);
    float y23 = y2 + t * (y3 - y2);
    float x34 = x3 + t * (x4 - x3);
    float y34 = y3 + t * (y4 - y3);
    float x123 = x12 + t * (x23 - x12);
    float y123 = y12 + t * (y23 - y12);
    float x234 = x23 + t * (x34 - x23);
    float y234 = y23 + t * (y34 - y23);
    *x = x123 + t * (x234 - x123);
    *y = y123 + t * (y234 - y123);
}
}   // namespace f4m_1421d86a0

// @f4 0x1421d87c0
// Scaleform::Render::Math2D::PointOnQuadCurve   render_math2d.h:414
namespace f4m_1421d87d0 {
namespace Scaleform { namespace Render { namespace Math2D {
    void PointOnQuadCurve(float, float, float, float, float, float, float, float*, float*);
}}}

// src: PC_PDB_2019 0x1421d87d0 (function name)
// src: PDB 1.10.155 (parameter names)
void Scaleform::Render::Math2D::PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x, float* y)
{
    float amount;
    float scale;

    amount = (x2 - x1) * t + x1;
    scale = (y2 - y1) * t + y1;
    *x = ((x3 - x2) * t + x2 - amount) * t + amount;
    *y = ((y3 - y2) * t + y2 - scale) * t + scale;
}
}   // namespace f4m_1421d87d0

// @f4 0x1421d8850
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421d8860 {
namespace Scaleform {
typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }
    UPInt Capacity;
};
template <class T, int SID>
struct AllocatorLH_POD {
    static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template <class ArrayDataT>
class ArrayBase {
public:
    typedef typename ArrayDataT::ValueType ValueType;
    void PushBack(const ValueType& val);
    ArrayDataT Data;
};
}

using namespace Scaleform;
typedef ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy> UByteData;

// src: PC_PDB_2019 0x1421d8860
template <>
void ArrayBase<UByteData>::PushBack(const unsigned char& val) {
    Data.PushBack(val);
}
}   // namespace f4m_1421d8860

// @f4 0x1421d88c0
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421d88d0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421d88d0
template <>
void ArrayBase<ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy> >::PushBack(unsigned int const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421d88d0

// @f4 0x1421d8940
// Scaleform::ArrayData<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421d8950 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d8950
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::PushBack(unsigned char const& val);
}
}   // namespace f4m_1421d8950

// @f4 0x1421d89b0
// Scaleform::ArrayData<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421d89c0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d89c0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy>::PushBack(unsigned int const& val);
}
}   // namespace f4m_1421d89c0

// @f4 0x1421d8a20
// Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType,Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421d8a30 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace Render {
class ShapeMeshProvider
{
public:
    enum I9gType : int;

    struct DrawLayerType
    {
        unsigned int StartPos;
        unsigned int StartFill;
        unsigned int FillCount;
        unsigned int StrokeStyle;
        Scaleform::Render::ShapeMeshProvider::I9gType Image9GridType;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d8a30
template <>
void ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, ArrayDefaultPolicy>::PushBack(Scaleform::Render::ShapeMeshProvider::DrawLayerType const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_1421d8a30

// @f4 0x1421d8ab0
// Scaleform::ArrayStaticBuffPOD<unsigned int,16,2>::PushBack   sf_arraystaticbuff.h:51
namespace f4m_1421d8ac0 {
struct MemoryHeap_1421d8ac0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1421d8ac0* Scaleform_Memory_pGlobalHeap;


struct ArrayStaticBuffPOD_1421d8ac0 {
    MemoryHeap_1421d8ac0* pHeap;
    size_t Size;
    size_t Reserved;
    uint32_t StaticBuff[16];
    uint32_t* Data;

    void PushBack(const uint32_t& val);
};

// src: PC_PDB_2019 0x1421d8ac0
void ArrayStaticBuffPOD_1421d8ac0::PushBack(const uint32_t& val) {
    if (Size < 16) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        uint32_t* newData;
        if (pHeap) {
            newData = static_cast<uint32_t*>(pHeap->Alloc(Reserved * sizeof(uint32_t), 0));
        } else {
            newData = static_cast<uint32_t*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(uint32_t), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<uint32_t*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(uint32_t)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1421d8ac0

// @f4 0x1421d8be0
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::VertexOutput::Fill,16,2>::PushBack   sf_arraystaticbuff.h:51
namespace f4m_1421d8bf0 {
struct MemoryHeap_1421d8bf0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8bf0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1421d8bf0*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8bf0*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1421d8bf0* Scaleform_Memory_pGlobalHeap;

struct Elem_1421d8bf0 { uint64_t a, b, c, d; };

struct ArrayStaticBuffPOD_1421d8bf0 {
    MemoryHeap_1421d8bf0* pHeap;
    size_t Size;
    size_t Reserved;
    Elem_1421d8bf0 StaticBuff[16];
    Elem_1421d8bf0* Data;

    void PushBack(const Elem_1421d8bf0& val);
};

// src: PC_PDB_2019 0x1421d8bf0
void ArrayStaticBuffPOD_1421d8bf0::PushBack(const Elem_1421d8bf0& val) {
    if (Size < 16) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        Elem_1421d8bf0* newData;
        if (pHeap) {
            newData = static_cast<Elem_1421d8bf0*>(pHeap->Alloc(Reserved * sizeof(Elem_1421d8bf0), 0));
        } else {
            newData = static_cast<Elem_1421d8bf0*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(Elem_1421d8bf0), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<Elem_1421d8bf0*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(Elem_1421d8bf0)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1421d8bf0

// @f4 0x1421d8d60
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::ShapeMeshProvider::TmpPathInfoType,32,2>::PushBack   sf_arraystaticbuff.h:51
namespace f4m_1421d8d70 {
struct MemoryHeap_1421d8d70 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8d70*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1421d8d70*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8d70*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1421d8d70* Scaleform_Memory_pGlobalHeap;

struct Elem_1421d8d70 { uint32_t a, b, c, d, e, f; };

typedef Elem_1421d8d70 ElemT_1421d8d70;
struct ArrayStaticBuffPOD_1421d8d70 {
    MemoryHeap_1421d8d70* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT_1421d8d70 StaticBuff[32];
    ElemT_1421d8d70* Data;

    void PushBack(const ElemT_1421d8d70& val);
};

// src: PC_PDB_2019 0x1421d8d70
void ArrayStaticBuffPOD_1421d8d70::PushBack(const ElemT_1421d8d70& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT_1421d8d70* newData;
        if (pHeap) {
            newData = static_cast<ElemT_1421d8d70*>(pHeap->Alloc(Reserved * sizeof(ElemT_1421d8d70), 0));
        } else {
            newData = static_cast<ElemT_1421d8d70*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(ElemT_1421d8d70), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT_1421d8d70*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(ElemT_1421d8d70)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1421d8d70

// @f4 0x1421d8f40
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::QuadTo   render_shapedatafloat.h:143
namespace f4m_1421d8f50 {
// src: PC_PDB_2019 0x1421d8f50 (function name)
// src: PDB 1.10.155 (class, struct and member names and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        size_t GetCapacity() const { return Capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, allocator of plain-data elements)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
        static void Construct(T* dest, const T& source) { *dest = source; }
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy; Reserve is a kept out-of-line copy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, PushBack)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef T ValueType;

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, PushBack)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        void PushBack(const typename ArrayDataT::ValueType& val) { Data.PushBack(val); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, member Data; WriteFloat is a kept out-of-line copy)
        template <class ContT>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(ContT& data) : Data(&data) {}

            void WriteChar(char v) { Data->PushBack(unsigned char(v)); }
            void WriteFloat(float v)
            {
                const unsigned char* p = (const unsigned char*)&v;
                Data->PushBack(p[0]);
                Data->PushBack(p[1]);
                Data->PushBack(p[2]);
                Data->PushBack(p[3]);
            }

        private:
            ContT* Data;
        };

        // src: PDB 1.10.155 (class template, members Status, Data, StartX, StartY, LastX, LastY; gaps named by offset)
        template <class ContT>
        class ShapeDataFloatTempl
        {
            enum DataStatus
            {
                Status_EdgeTo = 4
            };

            enum DataTags
            {
                Tag_QuadTo = 4
            };

        public:
            void QuadTo(float cx, float cy, float ax, float ay);

            unsigned char unknown000[0x10];
            DataStatus Status;
            unsigned char unknown014[0x34];
            ContT* Data;
            unsigned char unknown050[4];
            float StartX, StartY;
            float LastX, LastY;
        };

        template <>
        void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::QuadTo(float cx, float cy, float ax, float ay)
        {
            PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(*Data);
            encoder.WriteChar(Tag_QuadTo);
            encoder.WriteFloat(cx);
            encoder.WriteFloat(cy);
            encoder.WriteFloat(ax);
            encoder.WriteFloat(ay);
            Status = Status_EdgeTo;
            LastX = ax; LastY = ay;
        }
    }
}
}   // namespace f4m_1421d8f50

// @f4 0x1421d9040
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadEdge   render_shapedatafloat.h:236
namespace f4m_1421d9050 {
// src: PC_PDB_2019 0x1421d9050
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadEdge(ShapePosInfo*, float*) const,
// from Scaleform/Render/Render_ShapeMeshProvider.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the light-heap arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Light-heap array of plain data: pointer, size, capacity policy.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

// Light-heap array used for the style tables; only its size matters here.
template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    ArrayDefaultPolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

private:
    const ContainerType* pData;
};

// Float-backed shape data. The byte container is owned by the caller and
// referenced through Data; the style tables follow the interface subobject.
template<class ContainerType>
class ShapeDataFloatTempl
{
    enum DataTags
    {
        Tag_NewLayer = 0,
        Tag_NewPath  = 1,
        Tag_MoveTo   = 2,
        Tag_LineTo   = 3,
        Tag_QuadTo   = 4,
        Tag_CubicTo  = 5,
        Tag_EndPath  = 6,
        Tag_EndShape = 7
    };

public:
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;

private:
    UPInt      RefCount;
    int        Status;
    int        Unused14;
    ArrayLH<FillStyleType>   Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType*           Data;
    unsigned   StartingPos;
    float      StartX, StartY;
    float      LastX, LastY;
};

//------------------------------------------------------------------------
template<class ContainerType>
PathEdgeType ShapeDataFloatTempl<ContainerType>::ReadEdge(
    ShapePosInfo* pos, float* coord) const
{
    PathEdgeType ret = Edge_EndPath;
    PathDataDecoder<ContainerType> decoder(*Data);
    char tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    if (tag != Tag_EndPath)
    {
        ret = Edge_LineTo;
        coord[0] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        coord[1] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        if (tag == Tag_QuadTo || tag == Tag_CubicTo)
        {
            ret = Edge_QuadTo;
            coord[2] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
            coord[3] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        }
        if (tag == Tag_CubicTo)
        {
            ret = Edge_CubicTo;
            coord[4] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
            coord[5] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        }
    }
    return ret;
}

template class ShapeDataFloatTempl<
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace f4m_1421d9050

// @f4 0x1421d93f0
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadPathInfo   render_shapedatafloat.h:207
namespace f4m_1421d9400 {
// src: PC_PDB_2019 0x1421d9400
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/Render/Render_ShapeMeshProvider.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the light-heap arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Light-heap array of plain data: pointer, size, capacity policy.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

// Light-heap array used for the style tables; only its size matters here.
template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    ArrayDefaultPolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

private:
    const ContainerType* pData;
};

// Float-backed shape data. The byte container is owned by the caller and
// referenced through Data; the style tables follow the interface subobject.
template<class ContainerType>
class ShapeDataFloatTempl
{
    enum DataTags
    {
        Tag_NewLayer = 0,
        Tag_NewPath  = 1,
        Tag_MoveTo   = 2,
        Tag_LineTo   = 3,
        Tag_QuadTo   = 4,
        Tag_CubicTo  = 5,
        Tag_EndPath  = 6,
        Tag_EndShape = 7
    };

public:
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                                       unsigned* styles) const;

private:
    UPInt      RefCount;
    int        Status;
    int        Unused14;
    ArrayLH<FillStyleType>   Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType*           Data;
    unsigned   StartingPos;
    float      StartX, StartY;
    float      LastX, LastY;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataFloatTempl<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    if (pos->Pos >= Data->GetSize())
        return Shape_EndShape;

    ShapePathType ret = Shape_NewPath;
    PathDataDecoder<ContainerType> decoder(*Data);
    char tag = decoder.ReadChar(pos->Pos); ++pos->Pos;

    if (tag == Tag_EndShape)
        return Shape_EndShape;

    if (tag == Tag_NewLayer)
    {
        ret = Shape_NewLayer;
        tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    }

    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[0]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[1]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[2]);
    tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    coord[0] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
    coord[1] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
    return ret;
}

template class ShapeDataFloatTempl<
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace f4m_1421d9400

// @f4 0x1421d9860
// Scaleform::Render::MeshProvider::Release   render_primitive.h:178
namespace f4m_1421d9870 {
// Empty stub: returns immediately without touching any state.
void Render_MeshProvider_Release() {
}
}   // namespace f4m_1421d9870

// @f4 0x1421d9870
// Scaleform::Render::MeshProvider_RCImpl::Release   render_primitive.h:242
namespace f4m_1421d9880 {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void Release();
};

template <class T, int Stat>
class RefCountBase : public RefCountVImpl {
};

namespace Render {

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void Release() = 0;
};

class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider {
public:
    virtual void Release();
};

// src: PC_PDB_2019 0x1421d9880
void MeshProvider_RCImpl::Release() {
    RefCountVImpl::Release();
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d9880

// @f4 0x1421d9880
// Scaleform::ArrayDataBase<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421d9890 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421d9890
template <>
void ArrayDataBase<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<unsigned char, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned char*)Allocator::Realloc(Data, sizeof(unsigned char) * newCapacity);
        } else {
            Data = (unsigned char*)Allocator::Alloc(pheapAddr, sizeof(unsigned char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421d9890

// @f4 0x1421d9920
// Scaleform::ArrayDataBase<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421d9930 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421d9930
template <>
void ArrayDataBase<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<unsigned int, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned int*)Allocator::Realloc(Data, sizeof(unsigned int) * newCapacity);
        } else {
            Data = (unsigned int*)Allocator::Alloc(pheapAddr, sizeof(unsigned int) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421d9930

// @f4 0x1421d99c0
// Scaleform::ArrayDataBase<Scaleform::Render::ShapeMeshProvider::DrawLayerType,Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421d99d0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
class ShapeMeshProvider
{
public:
    enum I9gType : int;

    struct DrawLayerType
    {
        unsigned int StartPos;
        unsigned int StartFill;
        unsigned int FillCount;
        unsigned int StrokeStyle;
        Scaleform::Render::ShapeMeshProvider::I9gType Image9GridType;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d99d0
template <>
void ArrayDataBase<Scaleform::Render::ShapeMeshProvider::DrawLayerType, AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::ShapeMeshProvider::DrawLayerType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::ShapeMeshProvider::DrawLayerType) * newCapacity);
        } else {
            Data = (Scaleform::Render::ShapeMeshProvider::DrawLayerType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::ShapeMeshProvider::DrawLayerType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421d99d0

// @f4 0x1421d9a60
// Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421d9a70 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
struct ComplexFill;

struct DashArray;

struct StrokeStyleType
{
    float Width;
    float Units;
    unsigned int Flags;
    float Miter;
    unsigned long Color;
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;
    Scaleform::Ptr<Scaleform::Render::DashArray> pDashes;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d9a70
template <>
void ArrayDataBase<Scaleform::Render::StrokeStyleType, AllocatorLH<Scaleform::Render::StrokeStyleType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::StrokeStyleType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::StrokeStyleType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::StrokeStyleType) * newCapacity);
        } else {
            Data = (Scaleform::Render::StrokeStyleType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::StrokeStyleType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421d9a70

// @f4 0x1421d9b10
// Scaleform::ArrayData<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1421d9b20 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d9b20
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1421d9b20

// @f4 0x1421d9b90
// Scaleform::ArrayData<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1421d9ba0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d9ba0
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1421d9ba0

// @f4 0x1421d9c10
// Scaleform::ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType,Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1421d9c20 {
namespace Scaleform {

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace Render {
namespace ShapeMeshProvider {
struct DrawLayerType { uint32_t a; uint32_t b; };
}
}

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
    {
        if (newSize < Size)
        {
            if (newSize < (Policy.Capacity >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.Capacity)
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P>
{
    void Resize(uint64_t newSize);
};

// src: PC_PDB_2019 0x1421d9c20
template<>
void ArrayData<Render::ShapeMeshProvider::DrawLayerType, AllocatorLH_POD<Render::ShapeMeshProvider::DrawLayerType, 2>, ArrayDefaultPolicy>::Resize(uint64_t newSize)
{
    ResizeNoConstruct(this, newSize);
}

}
}   // namespace f4m_1421d9c20

// @f4 0x1421d9c90
// Scaleform::ArrayData<Scaleform::Render::FillStyleType,Scaleform::AllocatorLH<Scaleform::Render::FillStyleType,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1421d9ca0 {
struct Element
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

struct Object
{
    Element* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, count);
    if (count > oldCount)
    {
        Element* element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                element->unknown008 = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1421d9ca0

// @f4 0x1421d9d00
// Scaleform::ArrayData<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1421d9d10 {
struct Element
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint64_t unknown020;
};

struct ElementArray
{
    Element* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(ElementArray* array, ElementArray* other, uint64_t count);

void Scaleform_ArrayData_Resize_2(ElementArray* array, uint64_t count)
{
    uint64_t oldCount = array->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(array, array, count);
    if (count <= oldCount)
        return;
    Element* element = array->elements + oldCount;
    uint64_t remaining = count - oldCount;
    while (remaining != 0)
    {
        if (element)
        {
            element->unknown018 = 0;
            element->unknown020 = 0;
        }
        ++element;
        --remaining;
    }
}
}   // namespace f4m_1421d9d10

// @f4 0x1421d9d70
// Scaleform::ArrayDataBase<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421d9d80 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrData* self, void* heap, uint64_t newCap);

void target_1421d9d80(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1421d9d80

// @f4 0x1421d9dd0
// Scaleform::ArrayDataBase<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421d9de0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_2(ArrData* self, void* heap, uint64_t newCap);

void target_1421d9de0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_2(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_2(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1421d9de0

// @f4 0x1421d9e30
// Scaleform::ArrayDataBase<Scaleform::Render::ShapeMeshProvider::DrawLayerType,Scaleform::AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoC   sf_array.h:176
namespace f4m_1421d9e40 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_3(ArrData* self, void* heap, uint64_t newCap);

void target_1421d9e40(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_3(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_3(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1421d9e40

// @f4 0x1421d9f50
// Scaleform::Render::MorphInterpolator::Rewind   render_shapemeshprovider.cpp:156
namespace f4m_1421d9f60 {
struct Object;

struct Object
{
    uint8_t pad0[0x24];
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    int m7c; // +0x7c
    int m80; // +0x80
    int m84; // +0x84
    int m88; // +0x88
    int m8c; // +0x8c
    int m90; // +0x90
};


int Render_MorphInterpolator_Rewind(Object* apArg1)
{
    apArg1->m24 = apArg1->m5c;
    apArg1->m28 = apArg1->m60;
    apArg1->m2c = apArg1->m64;
    apArg1->m30 = apArg1->m68;
    apArg1->m34 = apArg1->m6c;
    apArg1->m38 = apArg1->m70;
    apArg1->m3c = apArg1->m74;
    apArg1->m40 = apArg1->m78;
    apArg1->m44 = apArg1->m7c;
    apArg1->m48 = apArg1->m80;
    apArg1->m4c = apArg1->m84;
    apArg1->m50 = apArg1->m88;
    apArg1->m54 = apArg1->m8c;
    apArg1->m58 = apArg1->m90;
    return apArg1->m90;
}
}   // namespace f4m_1421d9f60

// @f4 0x1421d9fc0
// Scaleform::Render::BitSet::Set   render_containers.h:1339
namespace f4m_1421d9fd0 {
struct BitSet_1421d9fd0 {
    uint32_t size;
    uint32_t* bits;
};

void Render_BitSet_resize(BitSet_1421d9fd0* set, uint32_t newSize);

void Render_BitSet_Set(BitSet_1421d9fd0* set, uint32_t index)
{
    if (index >= set->size)
        Render_BitSet_resize(set, index + 1);

    uint32_t* word = &set->bits[index >> 5];
    *word |= 1u << (index & 0x1f);
}
}   // namespace f4m_1421d9fd0

// @f4 0x1421da270
// Scaleform::Render::Matrix2x4<float>::SetRectToParl   render_matrix2x4.h:1117
namespace f4m_1421da280 {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template<typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4& SetParlToParl(const T* srcParl, const T* dstParl);

        // The rectangle as a parallelogram: its corners (x1,y1), (x2,y1) and (x2,y2).
        // src: PC_PDB_2019 0x1421da280
        Matrix2x4& SetRectToParl(T x1, T y1, T x2, T y2, const T* parl)
        {
            T src[6] = { x1, y1, x2, y1, x2, y2 };
            return SetParlToParl(src, parl);
        }
    };

    template Matrix2x4<float>& Matrix2x4<float>::SetRectToParl(float x1, float y1, float x2, float y2, const float* parl);
} }
}   // namespace f4m_1421da280

// @f4 0x1421da310
// Scaleform::Render::MorphInterpolator::SkipPathData   render_shapemeshprovider.cpp:144
namespace f4m_1421da320 {
// virtual void Scaleform::Render::MorphInterpolator::SkipPathData(Scaleform::Render::ShapePosInfo* pos1) const
// src: PC_PDB_2019 0x1421da320
namespace Scaleform { namespace Render {

struct ShapePosInfo;

class ShapeDataInterface
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class MorphShapeData
{
public:
    char pad[0x48];
    ShapeDataInterface Shape1;
    char pad2[0xb0 - 0x50];
    ShapeDataInterface Shape2;
};

class MorphInterpolator : public ShapeDataInterface
{
public:
    char pad[8];
    ShapeDataInterface* pShape;
    MorphShapeData* pMorph;
    unsigned int pad2;
    ShapePosInfo* Pos2() const { return (ShapePosInfo*)((char*)this + 0x24); }
    virtual void SkipPathData(ShapePosInfo* pos1) const;
};

// src: PC_PDB_2019 0x1421da320
void MorphInterpolator::SkipPathData(ShapePosInfo* pos1) const
{
    if (pMorph == 0)
    {
        pShape->SkipPathData(pos1);
        return;
    }
    pMorph->Shape1.SkipPathData(pos1);
    pMorph->Shape2.SkipPathData(Pos2());
}

}}
}   // namespace f4m_1421da320

// @f4 0x1421da360
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::StartLayer   render_shapedatafloat.h:99
namespace f4m_1421da370 {
struct Object_1421da370 {
    char* data;                  
    uint64_t count;              
    uint64_t capacity;           
};

struct Owner_1421da370 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint32_t dirty;              
    uint32_t unk14;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    Object_1421da370* buffer;    
};
void Scaleform_ArrayDataBase_Reserve(void*,void*,uint64_t);

void Render_ShapeDataFloatTempl_StartLayer(Owner_1421da370* owner)
{
    uint64_t newCount = owner->buffer->count + 1;
    Object_1421da370* buffer = owner->buffer;

    if (newCount < buffer->count) {
        if (newCount < buffer->capacity / 2)
            Scaleform_ArrayDataBase_Reserve((void*)buffer, (void*)buffer, newCount);
    } else if (newCount > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve((void*)buffer, (void*)buffer, newCount + newCount / 4);
    }

    char* data = buffer->data;
    buffer->count = newCount;
    data[newCount - 1] = 0;
    owner->dirty = 1;
}
}   // namespace f4m_1421da370

// @f4 0x1421da3e0
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::StartPath   render_shapedatafloat.h:107
namespace f4m_1421da3f0 {
namespace Scaleform
{

struct ArrayDefaultPolicy
{
    size_t Capacity;
    size_t GetMinCapacity() const { return Capacity >> 1; }
    size_t GetCapacity() const { return Capacity; }
};

template <typename T, int SID>
struct AllocatorLH_POD
{
};

template <typename T, typename Allocator, typename SizePolicy>
class ArrayDataBase
{
public:
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, size_t newCapacity);

    T* ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < Policy.GetMinCapacity())
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        T* data = Data;
        Size = newSize;
        return data;
    }
};

template <typename T, unsigned int SID, typename SizePolicy>
class ArrayLH_POD
{
public:
    ArrayDataBase<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;

    void PushBack(const T& val)
    {
        size_t newSize = Data.Size + 1;
        T* elements = Data.ResizeNoConstruct(this, newSize);
        elements[newSize - 1] = val;
    }
};

namespace Render
{

struct FillStyleType;
struct StrokeStyleType;

template <typename ContainerType>
class PathDataEncoder
{
public:
    ContainerType* Data;

    PathDataEncoder(ContainerType* data) : Data(data) {}

    void WriteUInt8(unsigned char v) { Data->PushBack(v); }
    unsigned int WriteUInt30(unsigned int v);
};

class ShapeDataInterface
{
public:
    void* vftable;
    size_t refCount;
};

template <typename ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    enum DataStatus
    {
        Status_Clean = 0,
        Status_Layer = 1,
        Status_Path = 2
    };

    DataStatus Status;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Fills;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Strokes;
    ContainerType* Data;
    unsigned int StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;

    void StartLayer();
    void StartPath(unsigned int leftStyle, unsigned int rightStyle, unsigned int strokeStyle);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421da3f0
void Scaleform::Render::ShapeDataFloatTempl<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::StartPath(
    unsigned int leftStyle, unsigned int rightStyle, unsigned int strokeStyle)
{
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* data = Data;
    PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(data);
    if (Status == Status_Clean)
        StartLayer();

    data->PushBack(1);
    encoder.WriteUInt30(leftStyle);
    encoder.WriteUInt30(rightStyle);
    encoder.WriteUInt30(strokeStyle);
    Status = Status_Path;
}
}   // namespace f4m_1421da3f0

// @f4 0x1421da540
// Scaleform::Render::TransformerWrapper<Scaleform::Render::Scale9GridInfo>::Transform   render_shapemeshprovider.h:57
namespace f4m_1421da550 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Render_Scale9GridInfo_Transform(void*);

void Render_TransformerWrapper_Transform(Object* apArg1)
{
    Render_Scale9GridInfo_Transform(apArg1->m8);
}
}   // namespace f4m_1421da550

// @f4 0x1421da550
// Scaleform::Render::TransformerWrapper<Scaleform::Render::Matrix2x4<float> >::Transform   render_shapemeshprovider.h:57
namespace f4m_1421da560 {
void Render_TransformerWrapper_Transform_2(int64_t argument1,float *argument2,float *argument3)
{
  float value1;
  float value2;
  float *value3;

  value3 = *(float **)(argument1 + 8);
  value1 = *argument2;
  value2 = *argument3;
  *argument2 = value2 * value3[1] + value1 * *value3 + value3[3];
  *argument3 = value2 * value3[5] + value1 * value3[4] + value3[7];
  return;
}
}   // namespace f4m_1421da560

// @f4 0x1421da5a0
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy> >::ValueAt   sf_array.h:480
namespace f4m_1421da5b0 {
// A view over a byte table: the table pointer sits at offset 0.
class ByteTable {
public:
    unsigned char Scaleform_ArrayBase_ValueAt(size_t index);

    unsigned char* entries;
};

// Returns the byte at the given index in the table.
unsigned char ByteTable::Scaleform_ArrayBase_ValueAt(size_t index)
{
    return entries[index];
}
}   // namespace f4m_1421da5b0

// @f4 0x1421da5b0
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteChar   render_pathdatapacker.h:207
namespace f4m_1421da5c0 {
namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 capacity;  // +0
};

template<class T, class P>
struct ArrayDataBase {
    T* data;                 // +0
    unsigned __int64 size;   // +8
    P policy;                // +0x10
};

template<class T, int N, class P>
struct ArrayLH_POD {
    ArrayDataBase<T, P> Data;  // +0
};

namespace Render {

template<class T>
struct PathDataEncoder {
    T* Data;  // +0
    void WriteChar(char v);
};

}  // namespace Render
}  // namespace Scaleform

extern "C" void Scaleform_ArrayDataBase_Reserve(void* dataArray, void* owner, unsigned __int64 newCapacity);

// src: PC_PDB_2019 0x1421da5c0
void Scaleform::Render::PathDataEncoder<
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>
>::WriteChar(char v) {
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* data = Data;
    unsigned __int64 newSize = data->Data.size + 1;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (newSize < data->Data.size) {
        if (newSize < (data->Data.policy.capacity >> 1))
            Scaleform_ArrayDataBase_Reserve(&data->Data, data, newSize);
    } else {
        if (newSize > data->Data.policy.capacity)
            Scaleform_ArrayDataBase_Reserve(&data->Data, data, newSize + (newSize >> 2));
    }

    unsigned char* buffer = data->Data.data;
    data->Data.size = newSize;
    buffer[newSize - 1] = (unsigned char)v;
}
}   // namespace f4m_1421da5c0

// @f4 0x1421da620
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteFloat   render_pathdatapacker.h:333
namespace f4m_1421da630 {
// src: PC_PDB_2019 0x1421da630 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* owner, unsigned __int64 capacity);

        // grows by a quarter, gives memory back once under half full
        void ResizeNoConstruct(const void* owner, unsigned __int64 newCount)
        {
            const unsigned __int64 current = Size;
            if (newCount < current)
            {
                if (newCount < (Policy.GetCapacity() >> 1))
                {
                    Reserve(owner, newCount);
                }
            }
            else if (newCount > Policy.GetCapacity())
            {
                Reserve(owner, newCount + (newCount >> 2));
            }
            Size = newCount;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, ValueType, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        typedef T ValueType;

        void PushBack(const T& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (member, PushBack)
    template <class Storage>
    class ArrayBase
    {
    public:
        typedef typename Storage::ValueType ValueType;

        void PushBack(const ValueType& item) { Data.PushBack(item); }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteFloat)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2> > : public PathDataPackerTypes
        {
        public:
            void WriteFloat(float v);

            ArrayLH_POD<unsigned char, 2>* Data;
        };

        void PathDataEncoder<ArrayLH_POD<unsigned char, 2> >::WriteFloat(float v)
        {
            // the float goes out as its four raw bytes, in memory order
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&v);
            Data->PushBack(bytes[0]);
            Data->PushBack(bytes[1]);
            Data->PushBack(bytes[2]);
            Data->PushBack(bytes[3]);
        }
    }
}
}   // namespace f4m_1421da630

// @f4 0x1421da780
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteUInt30   render_pathdatapacker.h:419
namespace f4m_1421da790 {
namespace Scaleform {
struct ArrayDefaultPolicy {
  size_t Capacity;
};
template <int Stat> struct AllocatorBaseLH {};
template <class T> struct ConstructorPOD {
  static void Construct(void *dst, const T &val) {
    *static_cast<T *>(dst) = val;
  }
};
template <class T, int Stat>
struct AllocatorLH_POD : AllocatorBaseLH<Stat>, ConstructorPOD<T> {};
template <class T, class Allocator, class SizePolicy> struct ArrayDataBase {
public:
  T *Data;
  size_t Size;
  SizePolicy Policy;
  size_t GetSize() const { return Size; }
  void Reserve(const void *, size_t);
  void ResizeNoConstruct(const void *heap, size_t newSize) {
    if (newSize < Size) {
      if (newSize < (Policy.Capacity >> 1))
        Reserve(heap, newSize);
    } else if (newSize > Policy.Capacity) {
      Reserve(heap, newSize + (newSize >> 2));
    }
    Size = newSize;
  }
};
template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
  typedef T ValueType;
  void PushBack(const T &val) {
    this->ResizeNoConstruct(this, this->GetSize() + 1);
    T *const &data = this->Data;
    Allocator::Construct(&data[this->GetSize() - 1], val);
  }
};
template <class D> class ArrayBase {
  D Data;

public:
  void PushBack(const typename D::ValueType &val) { Data.PushBack(val); }
};
template <class T, int Stat, class Policy>
class ArrayLH_POD
    : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Stat>, Policy>> {};
namespace Render {
template <class Container> class PathDataEncoder {
  Container *Data;

public:
  unsigned WriteUInt30(unsigned);
};
typedef ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> PathBytes;
template <>
// src: PC_PDB_2019 0x1421da790
unsigned PathDataEncoder<PathBytes>::WriteUInt30(unsigned v) {
  if (v <= 0x3fu) {
    Data->PushBack(static_cast<unsigned char>(v << 2));
    return 1;
  }
  if (v <= 0x3fffu) {
    Data->PushBack(static_cast<unsigned char>((v << 2) | 1));
    Data->PushBack(static_cast<unsigned char>(v >> 6));
    return 2;
  }
  if (v <= 0x3fffffu) {
    Data->PushBack(static_cast<unsigned char>((v << 2) | 2));
    Data->PushBack(static_cast<unsigned char>(v >> 6));
    Data->PushBack(static_cast<unsigned char>(v >> 14));
    return 3;
  }
  Data->PushBack(static_cast<unsigned char>((v << 2) | 3));
  Data->PushBack(static_cast<unsigned char>(v >> 6));
  Data->PushBack(static_cast<unsigned char>(v >> 14));
  Data->PushBack(static_cast<unsigned char>(v >> 22));
  return 4;
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421da790

// @f4 0x1421dbe20
// Scaleform::Render::ShapeMeshProvider::addStroke   render_shapemeshprovider.cpp:977
namespace f4m_1421dbe30 {
namespace Scaleform {
namespace Render {
struct ToleranceParams;
class TransformerBase;
class TessBase {
public:
  virtual ~TessBase();
  virtual void Clear();
  virtual float GetLastX() const;
  virtual float GetLastY() const;
  virtual void AddVertex(float, float);
  virtual void ClosePath();
  virtual void FinalizePath(unsigned, unsigned, bool, bool);
};
struct StrokeSorter {
  struct VertexType {
    float x, y, Dist;
    unsigned char segType;
    bool snapX, snapY;
  };
  struct PathType {
    unsigned start, numVer;
  };
  template <class T> struct Pages {
    void *pHeap;
    unsigned long long size, numPages, maxPages;
    T **pages;
    const T &operator[](unsigned long long i) const {
      return pages[i >> 4][i & 15];
    }
  };
  char sourceAndSortedPaths[120];
  Pages<VertexType> OutVertices;
  Pages<PathType> OutPaths;
  const VertexType &GetVertex(unsigned path, unsigned index) const {
    const PathType &p = OutPaths[path];
    unsigned n = p.numVer & 0xfffffff;
    if (index >= n)
      index -= n;
    return OutVertices[p.start + index];
  }
};
class Stroker : public TessBase { public: void GenerateStroke(TessBase*); };
struct MeshGenerator {
  char generatorState[0xa0];
  TessBase tess;
  char tessellationState[0x560];
  Stroker stroker;
  char strokeState[0x50];
  StrokeSorter mStrokeSorter;
};
void TessellateCubicCurve(TessBase *, const ToleranceParams &, float, float,
                          float, float, float, float);
void TessellateQuadCurve(TessBase *, const ToleranceParams *, float, float,
                         float, float);
class ShapeMeshProvider {
  void addToStrokeSorter(MeshGenerator *, const ToleranceParams &,
                         const TransformerBase *, unsigned, unsigned, float,
                         float);
  void addStroke(MeshGenerator *, const ToleranceParams &,
                 const TransformerBase *, unsigned, unsigned, float, float);
};
// src: PC_PDB_2019 0x1421dbe30
void ShapeMeshProvider::addStroke(MeshGenerator *gen,
                                  const ToleranceParams &param,
                                  const TransformerBase *tr, unsigned startPos,
                                  unsigned strokeStyleIdx, float snapOffset,
                                  float morphRatio) {
  addToStrokeSorter(gen, param, tr, startPos, strokeStyleIdx, snapOffset,
                    morphRatio);
  Stroker *stroker = &gen->stroker;
  stroker->Clear();
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned i = 0; i < unsigned(sorter.OutPaths.size); ++i) {
    unsigned n = sorter.OutPaths[i].numVer & 0xfffffff;
    for (unsigned j = 0; j < n;) {
      const StrokeSorter::VertexType &v = sorter.GetVertex(i, j++);
      switch (v.segType) {
      case 1:
        stroker->AddVertex(v.x, v.y);
        break;
      case 2: {
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateQuadCurve(stroker, &param, v.x, v.y, end.x, end.y);
        break;
      }
      case 3: {
        const StrokeSorter::VertexType &control = sorter.GetVertex(i, j++);
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateCubicCurve(stroker, param, v.x, v.y, control.x, control.y,
                             end.x, end.y);
        break;
      }
      }
    }
    stroker->GenerateStroke(&gen->tess);
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421dbe30

// @f4 0x1421dc080
// Scaleform::Render::ShapeMeshProvider::addStroke   render_shapemeshprovider.cpp:932
namespace f4m_1421dc090 {
namespace Scaleform {
namespace Render {
struct ToleranceParams;
class TransformerBase;
class TessBase {
public:
  virtual ~TessBase();
  virtual void Clear() = 0;
  virtual float GetLastX() const = 0;
  virtual float GetLastY() const = 0;
  virtual void AddVertex(float, float) = 0;
  virtual void ClosePath() = 0;
  virtual void FinalizePath(unsigned, unsigned, bool, bool) = 0;
};
struct StrokeSorter {
  struct VertexType {
    float x, y, Dist;
    unsigned char segType;
    bool snapX, snapY;
  };
  struct PathType {
    unsigned start, numVer;
  };
  template <class T> struct Pages {
    void *pHeap;
    unsigned long long size, numPages, maxPages;
    T **pages;
    const T &operator[](unsigned long long i) const {
      return pages[i >> 4][i & 15];
    }
  };
  char sourceAndSortedPaths[120];
  Pages<VertexType> OutVertices;
  Pages<PathType> OutPaths;
  const VertexType &GetVertex(unsigned path, unsigned index) const {
    const PathType &p = OutPaths[path];
    unsigned n = p.numVer & 0xfffffff;
    if (index >= n)
      index -= n;
    return OutVertices[p.start + index];
  }
};
struct MeshGenerator {
  char tessellationState[0x660];
  StrokeSorter mStrokeSorter;
};
void TessellateCubicCurve(TessBase *, const ToleranceParams &, float, float,
                          float, float, float, float);
void TessellateQuadCurve(TessBase *, const ToleranceParams *, float, float,
                         float, float);
class ShapeMeshProvider {
  void addToStrokeSorter(MeshGenerator *, const ToleranceParams &,
                         const TransformerBase *, unsigned, unsigned, float,
                         float);
  void addStroke(MeshGenerator *, TessBase *, const ToleranceParams &,
                 const TransformerBase *, unsigned, unsigned, float, float);
};
// src: PC_PDB_2019 0x1421dc090
void ShapeMeshProvider::addStroke(MeshGenerator *gen, TessBase *stroker,
                                  const ToleranceParams &param,
                                  const TransformerBase *tr, unsigned startPos,
                                  unsigned strokeStyleIdx, float snapOffset,
                                  float morphRatio) {
  addToStrokeSorter(gen, param, tr, startPos, strokeStyleIdx, snapOffset,
                    morphRatio);
  stroker->Clear();
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned i = 0; i < unsigned(sorter.OutPaths.size); ++i) {
    unsigned n = sorter.OutPaths[i].numVer & 0xfffffff;
    for (unsigned j = 0; j < n;) {
      const StrokeSorter::VertexType &v = sorter.GetVertex(i, j++);
      switch (v.segType) {
      case 1:
        stroker->AddVertex(v.x, v.y);
        break;
      case 2: {
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateQuadCurve(stroker, &param, v.x, v.y, end.x, end.y);
        break;
      }
      case 3: {
        const StrokeSorter::VertexType &control = sorter.GetVertex(i, j++);
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateCubicCurve(stroker, param, v.x, v.y, control.x, control.y,
                             end.x, end.y);
        break;
      }
      }
    }
    stroker->FinalizePath(0, 0, false, false);
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421dc090

// @f4 0x1421de400
// Scaleform::Render::fillStyleIsComplex   render_shapemeshprovider.cpp:711
namespace f4m_1421de410 {
struct Object_1421de410
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int flag, void* out);
};

void Scaleform_RefCountImpl_Release(void* ptr);

bool Scaleform_Render_fillStyleIsComplex(Object_1421de410* object, int flag)
{
    if (flag != 0)
    {
        struct Holder_1421de410
        {
            void* unk00;
            void* ptr;
        };

        Holder_1421de410 holder;
        holder.ptr = 0;
        object->unk20(flag, &holder);

        void* ptr = holder.ptr;
        bool result = ptr != 0;
        if (ptr != 0)
            Scaleform_RefCountImpl_Release(ptr);
        return result;
    }
    return false;
}
}   // namespace f4m_1421de410

// @f4 0x1421deb60
// Scaleform::Render::ShapeMeshProvider::perceiveImage9GridLayers   render_shapemeshprovider.cpp:698
namespace f4m_1421deb70 {
struct Object_1421deb70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Container_1421deb70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Object_1421deb70* entries;
    uint64_t count;
};

bool Render_ShapeMeshProvider_checkI9gLayer(Container_1421deb70* container, Object_1421deb70* entry);

void Render_ShapeMeshProvider_perceiveImage9GridLayers(Container_1421deb70* container)
{
    for (uint64_t i = 0; i < container->count; ++i) {
        Object_1421deb70* entry = &container->entries[i];
        if (entry->unk0c == 0) {
            if (Render_ShapeMeshProvider_checkI9gLayer(container, entry))
                entry->unk10 = 1;
        }
    }
}
}   // namespace f4m_1421deb70

// @f4 0x1421debd0
// Scaleform::Render::BitSet::resize   render_containers.h:1384
namespace f4m_1421debe0 {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
    virtual void* Realloc(void* oldPtr, size_t newSize);
};

namespace Render
{

class BitSet
{
public:
    void resize(unsigned int newSize);

    unsigned int Size;      // 0x00
    unsigned long Local;    // 0x04
    unsigned long* pData;   // 0x08
    MemoryHeap* pHeap;      // 0x10
};

// src: PC_PDB_2019 0x1421debe0
void BitSet::resize(unsigned int newSize)
{
    unsigned int oldWords = (Size + 31) >> 5;
    unsigned int newWords = (newSize + 31) >> 5;
    if (newWords < oldWords * 2)
        newWords = oldWords * 2;
    if (newWords > oldWords)
    {
        if (pData == &Local)
        {
            pData = (unsigned long*)pHeap->Alloc((size_t)newWords * 4, 0);
            pData[0] = Local;
        }
        else
        {
            pData = (unsigned long*)pHeap->Realloc(pData, (size_t)newWords * 4);
        }
        memset(pData + oldWords, 0, (size_t)(newWords - oldWords) * 4);
        Size = newWords << 5;
    }
}

}
}
}   // namespace f4m_1421debe0

// @f4 0x142b1ae80
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_refcount.h:402
namespace f4m_142b1ae90 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1ae90
