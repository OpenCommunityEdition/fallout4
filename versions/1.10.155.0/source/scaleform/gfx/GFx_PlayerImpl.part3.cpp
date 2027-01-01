#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1420faf80
// Scaleform::GFx::AutoTabSortFunctor::operator()   gfx_playerimpl.h:229
namespace f4m_1420faf90 {
// src: PC_PDB_2019 0x1420faf90 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member and method names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Abs)
        template <typename Number>
        inline const Number Abs(const Number value)
        {
            return (value >= 0) ? value : -value;
        }
    }

    namespace Render
    {
        template <class T> struct RectData;
        template <class T> class Rect;
        template <class T> class Point;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (members, constructor)
        template <>
        class Point<float>
        {
        public:
            Point(float xPos, float yPos) : x(xPos), y(yPos) {}

            float x;
            float y;
        };

        // src: PDB 1.10.155 (members)
        template <>
        struct RectData<float>
        {
            float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, HCenter, VCenter, Center)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect() {}

            float HCenter() const { return (x2 + x1) / 2; }
            float VCenter() const { return (y2 + y1) / 2; }
            Point<float> Center() const { return Point<float>(HCenter(), VCenter()); }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, both EncloseTransform forms)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void EncloseTransform(Rect<float>* bounds, const Rect<float>& area) const;

            Rect<float> EncloseTransform(const Rect<float>& area) const
            {
                Rect<float> bounds;
                EncloseTransform(&bounds, area);
                return bounds;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (the destructor in slot 0, the Matrix type, both GetLevelMatrix forms)
        class DisplayObjectBase
        {
        public:
            typedef Render::Matrix2x4<float> Matrix;

            virtual ~DisplayObjectBase();

            void GetLevelMatrix(Matrix* matrix) const;
            Matrix GetLevelMatrix() const
            {
                Matrix matrix;
                GetLevelMatrix(&matrix);
                return matrix;
            }
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base, virtual slot 93); the slots this function does not call are named by their vtable
        // offsets
        class InteractiveObject : public DisplayObject
        {
        public:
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual Render::Rect<float> GetFocusRect() const;
        };

        // src: PDB 1.10.155 (class, operator())
        class AutoTabSortFunctor
        {
        public:
            bool operator()(const InteractiveObject* a, const InteractiveObject* b) const;
        };

        // The order of tab stops when none are set: by rows from the top (bounds whose top edges, bottom edges or
        // centres lie within 20 of each other share a row), and within a row from the left.
        bool AutoTabSortFunctor::operator()(const InteractiveObject* a, const InteractiveObject* b) const
        {
            DisplayObjectBase::Matrix ma = a->GetLevelMatrix();
            DisplayObjectBase::Matrix mb = b->GetLevelMatrix();
            Render::Rect<float> aRect = ma.EncloseTransform(a->GetFocusRect());
            Render::Rect<float> bRect = mb.EncloseTransform(b->GetFocusRect());

            Render::Point<float> midpointA = aRect.Center();
            Render::Point<float> midpointB = bRect.Center();

            if (Alg::Abs(aRect.y1 - bRect.y1) <= 20.0f || Alg::Abs(aRect.y2 - bRect.y2) <= 20.0f ||
                Alg::Abs(midpointA.y - midpointB.y) <= 20.0f)
            {
                return midpointA.x < midpointB.x;
            }
            return midpointA.y < midpointB.y;
        }
    }
}
}   // namespace f4m_1420faf90

// @f4 0x1420fd8b0
// Scaleform::Render::Matrix3x4<float>::Append   render_matrix3x4.h:227
namespace f4m_1420fd8c0 {
extern uint64_t security_cookie;
extern void Render_Matrix3x4_MultiplyMatrix(uint64_t, uint64_t, uint64_t);

void Render_Matrix3x4_Append(uint32_t *argument1,uint64_t argument2)
{
  uint8_t buffer68 [32];
  uint32_t frame48[12];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer68;
  frame48[0] = *argument1;
  frame48[1] = argument1[1];
  frame48[2] = argument1[2];
  frame48[3] = argument1[3];
  frame48[4] = argument1[4];
  frame48[5] = argument1[5];
  frame48[6] = argument1[6];
  frame48[7] = argument1[7];
  frame48[8] = argument1[8];
  frame48[9] = argument1[9];
  frame48[10] = argument1[10];
  frame48[11] = argument1[0xb];
  Render_Matrix3x4_MultiplyMatrix((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(frame48));
  return;
}
}   // namespace f4m_1420fd8c0

// @f4 0x1420fd940
// Scaleform::Render::Matrix3x4<float>::Append   render_matrix3x4.h:233
namespace f4m_1420fd950 {
extern uint64_t security_cookie;
extern void Render_Matrix3x4_MultiplyMatrix_2(uint64_t, uint64_t, uint64_t);

void Render_Matrix3x4_Append_2(uint32_t *argument1,uint64_t argument2)
{
  uint8_t buffer68 [32];
  uint32_t frame48[12];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer68;
  frame48[0] = *argument1;
  frame48[1] = argument1[1];
  frame48[2] = argument1[2];
  frame48[3] = argument1[3];
  frame48[4] = argument1[4];
  frame48[5] = argument1[5];
  frame48[6] = argument1[6];
  frame48[7] = argument1[7];
  frame48[8] = argument1[8];
  frame48[9] = argument1[9];
  frame48[10] = argument1[10];
  frame48[11] = argument1[0xb];
  Render_Matrix3x4_MultiplyMatrix_2((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(frame48));
  return;
}
}   // namespace f4m_1420fd950

// @f4 0x1421001a0
// Scaleform::GFx::MovieImpl::GetASTimerMs   gfx_playerimpl.cpp:4869
namespace f4m_1421001b0 {
extern const char DAT_142eaf104[];
extern const unsigned char DAT_142eaf310[];

struct ScaleHeap
{
    virtual void h0() {}
    virtual void h1() {}
    virtual void h2() {}
    virtual void h3() {}
    virtual void h4() {}
    virtual void h5() {}
    virtual void h6() {}
    virtual void h7() {}
    virtual void h8() {}
    virtual void h9() {}
    virtual void h10() {}
    virtual void h11() {}
    virtual void free(void* data) {}
};

extern ScaleHeap* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_RefCountImpl_Release(void*);
extern "C" unsigned __int64 Scaleform_Timer_GetTicks();
extern "C" void Scaleform_String_ctor(void*);
extern "C" void Scaleform_LongFormatter_ctor(void*, unsigned __int64);
extern "C" void Scaleform_Formatter_dtor(void*);
extern "C" void Scaleform_LongFormatter_Convert(void*);
extern "C" __int64 strtoui64(__int64, int, int);

struct ScaleStringData
{
    char pad00[8];
    long refCount;
    char chars;
};

struct ScaleString
{
    ScaleStringData* data;
};

struct State;

struct StateVtbl
{
    char pad00[8];
    void (*setTimerText)(State*, const char*, ScaleString*);
    void (*setTimerValue)(State*, const char*, char*);
};

struct State
{
    StateVtbl* vptr;
    char pad08[0x10];
    int mode;
};

struct StateBagVtbl
{
    char pad00[0x18];
    State* (*getStateAddRef)(void*, unsigned int);
};

struct StateBag
{
    StateBagVtbl* vptr;

    State* getStateAddRef(unsigned int index)
    {
        return vptr->getStateAddRef(this, index);
    }
};

struct MovieImpl
{
    char pad00[0x10];
    StateBag stateBag;
    char pad18[0x2900];
    unsigned __int64 startTickMs;
};

struct FormatterVtbl
{
    char pad00[0x60];
    void (*freeHeap)(void*);
};

struct LongFormatter
{
    void* vptr;
    char pad08[0x10];
    void* initVtable;
    char pad20[8];
    char* valueStr;
    char pad30[0x28];
};

struct StatePtr
{
    State* p;
};

unsigned __int64 GFx_MovieImpl_GetASTimerMs(MovieImpl* movie) // src: PC_PDB_2019 0x1421001b0
{
    StatePtr state = { movie->stateBag.getStateAddRef(34) };
    if ( state.p != 0 )
    {
        Scaleform_RefCountImpl_Release(state.p);
        if ( state.p->mode == 0 )
        {
            unsigned __int64 elapsed = Scaleform_Timer_GetTicks() / 1000 - movie->startTickMs;
            LongFormatter f;
            Scaleform_LongFormatter_ctor(&f, elapsed);
            Scaleform_LongFormatter_Convert(&f);
            state.p->vptr->setTimerValue(state.p, DAT_142eaf104, f.valueStr);
            f.initVtable = (void*)DAT_142eaf310;
            Scaleform_Formatter_dtor(&f);
            return elapsed;
        }

        ScaleString tstr;
        Scaleform_String_ctor(&tstr);
        state.p->vptr->setTimerText(state.p, DAT_142eaf104, &tstr);
        unsigned __int64 result = (unsigned __int64)strtoui64(
            (__int64)((char*)((uintptr_t)tstr.data & ~(uintptr_t)3) + 0xc), 0, 10);
        ScaleStringData* data = (ScaleStringData*)((uintptr_t)tstr.data & ~(uintptr_t)3);
        unsigned __int64 savedResult = result;
        if ( _InterlockedDecrement(&data->refCount) == 0 )
        {
            Scaleform_Memory_pGlobalHeap->free(data);
            return savedResult;
        }
        return result;
    }
    return Scaleform_Timer_GetTicks() / 1000 - movie->startTickMs;
}
}   // namespace f4m_1421001b0

// @f4 0x1421029c0
// Scaleform::GFx::MovieImpl::HitTest   gfx_playerimpl.cpp:3266
namespace f4m_1421029d0 {
extern const __m128 DAT_142c68f30, DAT_142c4c7e0;
extern void GFx_DisplayObjectBase_TransformPointToLocal(const void *, void *, const void *, bool,
                          const void *);
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
  T x, y;
  Point() {}
  Point(float x, float y) : x(x), y(y) {}
};
template <class T> class Rect {
public:
  float x1, y1, x2, y2;
  bool contains(const Point<T> &p) const {
    return x2 >= p.x && p.x >= x1 && y2 >= p.y && p.y >= y1;
  }
};
template <class T> class Matrix2x4 {
public:
  void TransformByInverse(Point<T> *, const Point<T> &) const;
  __m128 rows[2];
  Matrix2x4() {
    rows[0] = DAT_142c68f30;
    rows[1] = DAT_142c4c7e0;
  }
};
} // namespace Render
namespace GFx {
typedef Render::Point<float> Point;
typedef Render::Rect<float> Rect;
typedef Render::Matrix2x4<float> Matrix;
class Movie {
public:
  enum HitTestType { Bounds, Shape, Button, ShapeNoInvisible };
};
struct InteractiveObject;
struct TopMostDescr {
  InteractiveObject *pResult;
  Point LocalPt;
  InteractiveObject *pIgnoreMC;
  void *pHitArea;
  unsigned ControllerIdx;
  bool TestAll;
  TopMostDescr(unsigned idx) : pIgnoreMC(0), pHitArea(0), TestAll(false) {
    ControllerIdx = idx;
  }
};
struct AvmInteractive {
  struct Methods {
    void *previous[12];
    bool (*actsAsButton)(AvmInteractive *);
  } *methods;
};
struct AvmObject {
  struct Methods {
    void *previous;
    AvmInteractive *(*asInteractiveObject)(AvmObject *);
  } *methods;
};
struct InteractiveObject {
  struct Methods {
    void *base[14];
    bool (*has3D)(InteractiveObject *);
    void *beforeBounds[46];
    Rect *(*bounds)(InteractiveObject *, Rect *, const Matrix &);
    void *rectBounds;
    bool (*pointTestLocal)(InteractiveObject *, const Point &, unsigned char);
    int (*getTopMost)(InteractiveObject *, const Point &, TopMostDescr &);
  } *methods;
  char baseState[48];
  InteractiveObject *pParent;
  char displayState[45];
  unsigned char AvmObjOffset;
  AvmObject *getAvm() {
    return reinterpret_cast<AvmObject *>(reinterpret_cast<unsigned *>(this) +
                                         AvmObjOffset);
  }
};
class MovieImpl : public Movie {
  char movieState[16];
  struct MovieRoot {
    char baseState[32];
    unsigned char AVMVersion;
  } *pASMovieRoot;
  char rootState[56];
  struct LevelInfo {
    int level;
    InteractiveObject *movie;
  };
  struct {
    LevelInfo *Data;
    size_t Size, Capacity;
  } MovieLevels;
  char viewState[112];
  float ViewOffsetX, ViewOffsetY;
  char viewModes[8];
  Rect VisibleFrameRect, SafeRect;
  Matrix ViewportMatrix;
  struct {
    float Sx, Sy;
    void Set(float a, float b) {
      Sx = a;
      Sy = -b;
    }
  } ScreenToWorld;

public:
  virtual bool HitTest(float, float, HitTestType, unsigned);
};
// src: PC_PDB_2019 0x1421029d0
bool MovieImpl::HitTest(float x, float y, HitTestType testCond,
                        unsigned controllerIdx) {
  Point pt(x, y), ptMv;
  ViewportMatrix.TransformByInverse(&ptMv, pt);
  ScreenToWorld.Set((ptMv.x - ViewOffsetX * 20.0f) /
                            (VisibleFrameRect.x2 - VisibleFrameRect.x1) * 2.0f -
                        1.0f,
                    (ptMv.y - ViewOffsetY * 20.0f) /
                            (VisibleFrameRect.y2 - VisibleFrameRect.y1) * 2.0f -
                        1.0f);
  for (unsigned i = static_cast<unsigned>(MovieLevels.Size); i;) {
    InteractiveObject *movie = MovieLevels.Data[--i].movie;
    Rect movieLocalBounds;
    movie->methods->bounds(movie, &movieLocalBounds, Matrix());
    GFx_DisplayObjectBase_TransformPointToLocal(movie, &pt, &ptMv, false, 0);
    if (!movieLocalBounds.contains(pt) && !movie->methods->has3D(movie))
      continue;
    switch (testCond) {
    case Bounds:
      if (movie->methods->pointTestLocal(movie, pt, 0))
        return true;
      break;
    case Shape:
      if (movie->methods->pointTestLocal(movie, pt, 1))
        return true;
      break;
    case ShapeNoInvisible:
      if (movie->methods->pointTestLocal(movie, pt, 3))
        return true;
      break;
    case Button: {
      TopMostDescr descr(controllerIdx);
      if (pASMovieRoot->AVMVersion == 1) {
        if (movie->methods->getTopMost(movie, pt, descr) == 1)
          return true;
      } else {
        descr.TestAll = true;
        if (movie->methods->getTopMost(movie, pt, descr) == 1)
          for (InteractiveObject *obj = descr.pResult; obj; obj = obj->pParent)
            if (obj->AvmObjOffset) {
              AvmObject *avm = obj->getAvm();
              AvmInteractive *interactive =
                  avm->methods->asInteractiveObject(avm);
              if (interactive->methods->actsAsButton(interactive))
                return true;
            }
      }
      break;
    }
    }
  }
  return false;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421029d0

// @f4 0x142104be0
// Scaleform::Render::Matrix3x4<float>::Prepend   render_matrix3x4.h:215
namespace f4m_142104bf0 {
extern uint64_t security_cookie;
extern void Render_Matrix3x4_MultiplyMatrix(uint64_t, uint64_t, uint64_t);

void Render_Matrix3x4_Prepend(uint32_t *argument1,uint64_t argument2)
{
  uint8_t buffer68 [32];
  uint32_t frame48[12];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer68;
  frame48[0] = *argument1;
  frame48[1] = argument1[1];
  frame48[2] = argument1[2];
  frame48[3] = argument1[3];
  frame48[4] = argument1[4];
  frame48[5] = argument1[5];
  frame48[6] = argument1[6];
  frame48[7] = argument1[7];
  frame48[8] = argument1[8];
  frame48[9] = argument1[9];
  frame48[10] = argument1[10];
  frame48[11] = argument1[0xb];
  Render_Matrix3x4_MultiplyMatrix((uint64_t)(argument1), (uint64_t)(frame48), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_142104bf0

