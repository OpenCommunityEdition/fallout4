#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>
#include <stdint.h>
#include <string.h>

// @f4 0x142256ed0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::applyFilter   as3_obj_display_bitmapdata.cpp:266
namespace f4m_142256ee0 {
extern const char DAT_142edbad0[];
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
  T x, y;
  Point(T x, T y) : x(x), y(y) {}
};
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
};
class Filter {
public:
  char refState[16];
  int Type;
};
class DrawableImage {
public:
  void ApplyFilter(DrawableImage *, const Rect<long> &, const Point<long> &,
                   Filter *);
};
} // namespace Render
namespace GFx {
class ASStringManager;
class ASStringNode {
public:
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned long RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASConstString {
public:
  ASStringNode *pNode;
  ASConstString(ASStringNode *node) : pNode(node) {}
};
class ASString : public ASConstString {
public:
  ASString(ASStringNode *const &p) : ASConstString(p) { ++pNode->RefCount; }
  ASString(const ASString &rhs) : ASConstString(rhs.pNode) {
    ++pNode->RefCount;
  }
  ~ASString() {
    ASStringNode *p = pNode;
    if (!--p->RefCount)
      p->ReleaseNode();
  }
};
namespace AS3 {
class Value;
class VM {
public:
  char vmState[32];
  struct UI {
    virtual ~UI();
    virtual void Output(int, const char *);
  } *pUI;
  enum ErrorID {
    UnsupportedTransparency = 2077,
    NullArgument = 2007,
    InvalidBitmap = 2015,
    InvalidArgument = 1508
  };
  class Error {
    int id;
    ASString Message;

  public:
    Error(ErrorID, VM &);
  };
  void AS3_VM_ThrowArgumentError(const Error &) throw();
};

struct Traits {
  char state[128];
  VM *pVM;
};
namespace Instances {
namespace fl {
class Object {
public:
  virtual ~Object();
  void *gcLinks[4];
  Traits *pTraits;
  void *DynAttrs;
  void *pUserDataHolder;
};
} // namespace fl
namespace fl_geom {
class Point : public fl::Object {
public:
  double x, y;
};
class Rectangle : public fl::Object {
public:
  double height, width, x, y;
};
} // namespace fl_geom
namespace fl_filters {
class BitmapFilter : public fl::Object {
public:
  Render::Filter *pFilter;
};
} // namespace fl_filters
namespace fl_display {
class BitmapData : public fl::Object {

  VM &GetVM() const { return *pTraits->pVM; }

public:
  Render::DrawableImage *getDrawableImageFromBitmapData(BitmapData *);

  void transparentGet(bool &);
  void applyFilter(const Value &, BitmapData *, fl_geom::Rectangle *,
                   fl_geom::Point *, fl_filters::BitmapFilter *);
};
// src: PC_PDB_2019 0x142256ee0
void BitmapData::applyFilter(const Value &, BitmapData *sourceBitmapData,
                             fl_geom::Rectangle *sourceRect,
                             fl_geom::Point *destPoint,
                             fl_filters::BitmapFilter *filter) {
  if (!sourceBitmapData) {
    VM &vm = GetVM();
    vm.AS3_VM_ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!sourceRect) {
    VM &vm = GetVM();
    vm.AS3_VM_ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!destPoint) {
    VM &vm = GetVM();
    vm.AS3_VM_ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!filter) {
    VM &vm = GetVM();
    vm.AS3_VM_ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  Render::DrawableImage *dst = getDrawableImageFromBitmapData(this);
  if (!dst) {
    VM &vm = GetVM();
    vm.AS3_VM_ThrowArgumentError(VM::Error(VM::InvalidBitmap, vm));
    return;
  }
  Render::DrawableImage *src = getDrawableImageFromBitmapData(sourceBitmapData);
  Render::Rect<long> rect = {(long)sourceRect->x, (long)sourceRect->y,
                             (long)(sourceRect->x + sourceRect->width),
                             (long)(sourceRect->y + sourceRect->height)};
  Render::Point<long> pt((long)destPoint->x, (long)destPoint->y);
  Render::Filter *f = filter->pFilter;
  if (!f) {
    GetVM().pUI->Output(2, DAT_142edbad0);
    return;
  }
  {
    bool transparent;
    transparentGet(transparent);
    switch (f->Type) {
    case 0:
    case 8:
      break;
    case 1:
    case 2:
    case 3:
      if (!transparent) {
        VM &vm = GetVM();
        vm.AS3_VM_ThrowArgumentError(VM::Error(VM::UnsupportedTransparency, vm));
        return;
      }
      break;
    case 10: {
      bool sourceTransparent;
      sourceBitmapData->transparentGet(sourceTransparent);
      if (sourceTransparent != transparent) {
        VM &vm = GetVM();
        vm.AS3_VM_ThrowArgumentError(VM::Error(VM::UnsupportedTransparency, vm));
        return;
      }
      break;
    }
    default:
      GetVM().pUI->Output(2, DAT_142edbad0);
      return;
    }
    dst->ApplyFilter(src, rect, pt, f);
  }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142256ee0

// @f4 0x142258220
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::copyChannel   as3_obj_display_bitmapdata.cpp:412
namespace f4m_142258230 {
namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1422d8660
template <class T>
class Rect {
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point {
public:
    Point(T x, T y) : x(x), y(y) {}

    T x, y;
};

class DrawableImage {
public:
    enum ChannelBits { Red = 1, Green = 2, Blue = 4, Alpha = 8 };

    void CopyChannel(DrawableImage* source, const Rect<long>& sourceRect,
                     const Point<long>& destPoint, ChannelBits sourceChannel,
                     ChannelBits destChannel);
};

} // namespace Render

namespace GFx {

class ASStringManager;

// src: PC_PDB_2019 0x1421aca00
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode();

    // src: PC_PDB_2019 0x1420c65c0
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// src: Reasoned string handle layout from the error message's reference release.
class ASString {
public:
    ~ASString() { pNode->Release(); }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Value;
class VM;

// src: Reasoned object layout from the object and traits references.
template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();

    unsigned RefCount;
    unsigned RootIndex;
    RefCountCollector<Stat>* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
};

class Traits : public RefCountBaseGC<328> {
public:
    const Traits* pParent;
    void* pTypeInfo;
    void* pConstructor;
    void* pNamespace;
    void* pName;
    void* pSlots;
    void* pVTable;
    void* pInterfaces;
    unsigned SlotCount;
    unsigned Flags;
    void* pClass;
    void* pInstanceTraits;
    VM* pVM;
};

// src: PC_PDB_2019 0x14205fb80
class VM {
public:
    enum ErrorID {
        eNullArgumentError = 2007,
        eInvalidBitmapData = 2015
    };

    class Error {
    public:
        Error(ErrorID errorId, VM& vm);

    private:
        ErrorID Id;
        ASString Message;
    };

    // Q14: ActionScript exceptions are recorded by the VM.
    void AS3_VM_ThrowArgumentError(const Error& error) throw();

    // src: Reasoned name for reporting a VM error by ID.
    void ThrowError(ErrorID errorId)
    {
        AS3_VM_ThrowArgumentError(Error(errorId, *this));
    }
};

// src: PC_PDB_2019 0x142061e40
class Object : public RefCountBaseGC<328> {
public:
    VM& GetVM() const { return *pTraits->pVM; }

private:
    class UserDataHolder;

    Traits* pTraits;
    void* pDynamicSlots;
    UserDataHolder* pUserData;
};

namespace Instances {
namespace fl {

// src: PC_PDB_2019 0x142166f40
class Object : public AS3::Object {};

} // namespace fl

namespace fl_geom {

// src: PC_PDB_2019 0x142258230
class Rectangle : public fl::Object {
public:
    double height;
    double width;
    double x;
    double y;
};

class Point : public fl::Object {
public:
    double x;
    double y;
};

} // namespace fl_geom

namespace fl_display {

// src: PC_PDB_2019 0x142258230
class BitmapData : public fl::Object {
public:
    void copyChannel(const Value& result, BitmapData* sourceBitmapData,
                     fl_geom::Rectangle* sourceRect, fl_geom::Point* destPoint,
                     unsigned long sourceChannel, unsigned long destChannel);
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
};

// src: PC_PDB_2019 0x142258230
void BitmapData::copyChannel(const Value&, BitmapData* sourceBitmapData,
                             fl_geom::Rectangle* sourceRect, fl_geom::Point* destPoint,
                             unsigned long sourceChannel, unsigned long destChannel)
{
    if (!sourceBitmapData) {
        VM& vm = GetVM();
        vm.AS3_VM_ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    if (!sourceRect) {
        VM& vm = GetVM();
        vm.AS3_VM_ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    if (!destPoint) {
        return GetVM().ThrowError(VM::eNullArgumentError);
    }

    const fl_geom::Point& destination = *destPoint;
    Render::DrawableImage* dest = getDrawableImageFromBitmapData(this);
    Render::DrawableImage* source = getDrawableImageFromBitmapData(sourceBitmapData);
    if (dest && source) {
        const Render::Point<long> point(static_cast<long>(destination.x),
                                        static_cast<long>(destination.y));
        Render::Rect<long> rect = {
            static_cast<long>(sourceRect->x), static_cast<long>(sourceRect->y),
            static_cast<long>(sourceRect->x + sourceRect->width),
            static_cast<long>(sourceRect->y + sourceRect->height)
        };
        dest->CopyChannel(
            source, rect,
            point,
            static_cast<Render::DrawableImage::ChannelBits>(sourceChannel),
            static_cast<Render::DrawableImage::ChannelBits>(destChannel));
    } else {
        GetVM().ThrowError(VM::eInvalidBitmapData);
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142258230

// @f4 0x14225ea00
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::hitTestObject   as3_obj_display_displayobject.cpp:977
namespace f4m_14225ea10 {
// src: PC_PDB_2019 0x14225ea10
// void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::hitTestObject(bool& result, DisplayObject* obj)
// (Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp): whether the world-space bounds of two display
// objects overlap.

// Matrix2x4<float> identity rows ({1,0,0,0} and {0,1,0,0}).
extern const __m128 DAT_142c68f30;
extern const __m128 DAT_142c4c7e0;

namespace Scaleform
{
// src: Scaleform SDK (Ptr<C>, only the pointer is needed)
template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render
{
    // src: Scaleform SDK (Render::Rect<T>)
    template <typename T>
    class Rect
    {
    public:
        bool IsEmpty() const { return x2 == x1 && y2 == y1; }
        bool Intersects(const Rect<T>& r) const
        {
            if (y2 >= r.y1 && r.y2 >= y1 && r.x2 >= x1 && x2 >= r.x1)
                return true;
            return false;
        }

        T x1;   // 00
        T y1;   // 04
        T x2;   // 08
        T y2;   // 0c
    };
    typedef Rect<float> RectF;

    template <typename T>
    class Matrix2x4Data
    {
    public:
        __declspec(align(16)) T M[2][4];
    };

    // src: Scaleform SDK (Render::Matrix2x4<T>)
    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4() { SetIdentity(); }

        void SetIdentity()
        {
            _mm_store_ps(this->M[0], DAT_142c68f30);
            _mm_store_ps(this->M[1], DAT_142c4c7e0);
        }

        void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    };
    typedef Matrix2x4<float> Matrix2F;
}

namespace GFx
{
    // src: Scaleform SDK (GFx::DisplayObjectBase, virtual slots up to GetBounds)
    class DisplayObjectBase
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void VirtualSlot12();
        virtual void VirtualSlot13();
        virtual void VirtualSlot14();
        virtual void VirtualSlot15();
        virtual void VirtualSlot16();
        virtual void VirtualSlot17();
        virtual void VirtualSlot18();
        virtual void VirtualSlot19();
        virtual void VirtualSlot20();
        virtual void VirtualSlot21();
        virtual void VirtualSlot22();
        virtual void VirtualSlot23();
        virtual void VirtualSlot24();
        virtual void VirtualSlot25();
        virtual void VirtualSlot26();
        virtual void VirtualSlot27();
        virtual void VirtualSlot28();
        virtual void VirtualSlot29();
        virtual void VirtualSlot30();
        virtual void VirtualSlot31();
        virtual void VirtualSlot32();
        virtual void VirtualSlot33();
        virtual void VirtualSlot34();
        virtual void VirtualSlot35();
        virtual void VirtualSlot36();
        virtual void VirtualSlot37();
        virtual void VirtualSlot38();
        virtual void VirtualSlot39();
        virtual void VirtualSlot40();
        virtual void VirtualSlot41();
        virtual void VirtualSlot42();
        virtual void VirtualSlot43();
        virtual void VirtualSlot44();
        virtual void VirtualSlot45();
        virtual void VirtualSlot46();
        virtual void VirtualSlot47();
        virtual void VirtualSlot48();
        virtual void VirtualSlot49();
        virtual void VirtualSlot50();
        virtual void VirtualSlot51();
        virtual void VirtualSlot52();
        virtual void VirtualSlot53();
        virtual void VirtualSlot54();
        virtual void VirtualSlot55();
        virtual void VirtualSlot56();
        virtual void VirtualSlot57();
        virtual void VirtualSlot58();
        virtual void VirtualSlot59();
        virtual void VirtualSlot60();
        virtual Render::RectF GetBounds(const Render::Matrix2F& t) const;   // 1e8

        void GetWorldMatrix(Render::Matrix2F* pmat) const;
    };

    class DisplayObject : public DisplayObjectBase
    {
    };

namespace AS3
{
namespace Instances
{
namespace fl_display
{
    // src: PC_PDB_2019 (AS3::Instances::fl_display::DisplayObject, the members used here)
    class DisplayObject
    {
    public:
        void hitTestObject(bool& result, DisplayObject* obj);

        char unk00[0x60];                 // EventDispatcher base, LoaderInfo
        Ptr<GFx::DisplayObject> pDispObj;   // 60
    };

    void DisplayObject::hitTestObject(bool& result, DisplayObject* obj)
    {
        Render::Matrix2F m;
        result = false;
        Render::RectF bounds1 = pDispObj->GetBounds(m);
        if (bounds1.IsEmpty())
            return;
        if (!obj)
            return;
        GFx::DisplayObject* pOtherDispObj = obj->pDispObj.GetPtr();
        m.SetIdentity();
        Render::RectF bounds2 = pOtherDispObj->GetBounds(m);
        if (bounds2.IsEmpty())
            return;

        Render::RectF r1;
        m.SetIdentity();
        pDispObj->GetWorldMatrix(&m);
        m.EncloseTransform(&r1, bounds1);
        Render::RectF r2;
        m.SetIdentity();
        obj->pDispObj->GetWorldMatrix(&m);
        m.EncloseTransform(&r2, bounds2);
        result = r1.Intersects(r2);
    }
}
}
}
}
}
}   // namespace f4m_14225ea10

// @f4 0x142261000
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::paletteMap   as3_obj_display_bitmapdata.cpp:811
namespace f4m_142261010 {
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
  T x, y;
  Point(T x, T y) : x(x), y(y) {}
};
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
};
class DrawableImage {
public:
  void PaletteMap(DrawableImage *, const Rect<long> &, const Point<long> &,
                  unsigned long **);
};
} // namespace Render
namespace GFx {
class ASStringManager;
class ASStringNode {
public:
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned long RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASConstString {
public:
  ASStringNode *pNode;
  ASConstString(ASStringNode *node) : pNode(node) {}
};
class ASString : public ASConstString {
public:
  ASString(ASStringNode *const &p) : ASConstString(p) { ++pNode->RefCount; }
  ASString(const ASString &rhs) : ASConstString(rhs.pNode) {
    ++pNode->RefCount;
  }
  ~ASString() {
    ASStringNode *p = pNode;
    if (!--p->RefCount)
      p->ReleaseNode();
  }
};
namespace AS3 {
class CheckResult {
public:
  bool Result;
  CheckResult(const CheckResult &r) : Result(r.Result) {}
  operator bool() const { return Result; }
};
class Value {
public:
  char state[16];
  void *object;
  void *closure;
  CheckResult Convert2UInt32(unsigned long &) const;
};

class VM {
public:
  enum ErrorID {
    NullArgument = 2007,
    InvalidBitmap = 2015,
    InvalidArgument = 1508
  };
  class Error {
    int id;
    ASString Message;

  public:
    Error(ErrorID, VM &);
  };
  void AS3_VM_ThrowArgumentError(const Error &) throw();
};

struct Traits {
  char state[128];
  VM *pVM;
};
namespace Impl {
class SparseArray {
public:
  const Value &At(unsigned __int64) const;
};
} // namespace Impl
namespace Instances {
namespace fl {
class Object {
public:
  virtual ~Object();
  void *gcLinks[4];
  Traits *pTraits;
  void *DynAttrs;
  void *pUserDataHolder;
};
} // namespace fl
namespace fl {
class Array : public Object {
public:
  Impl::SparseArray data;
};
} // namespace fl
namespace fl_geom {
class Point : public fl::Object {
public:
  double x, y;
};
class Rectangle : public fl::Object {
public:
  double height, width, x, y;
};
} // namespace fl_geom
namespace fl_display {
class BitmapData : public fl::Object {

  VM &GetVM() const { return *pTraits->pVM; }

public:
  Render::DrawableImage *getDrawableImageFromBitmapData(BitmapData *);
  void paletteMap(Value &, unsigned, const Value *const);
};

// src: PC_PDB_2019 0x142261010
void BitmapData::paletteMap(Value &result, unsigned argc,
                            const Value *const argv) {
  if (argc < 3)
    return;
  BitmapData *bitmap = static_cast<BitmapData *>(argv[0].object);
  fl_geom::Rectangle *rect = static_cast<fl_geom::Rectangle *>(argv[1].object);
  fl_geom::Point *point = static_cast<fl_geom::Point *>(argv[2].object);
  if (!bitmap) {
    VM &vm = GetVM();
    vm.AS3_VM_ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!rect) {
    VM &vm = GetVM();
    vm.AS3_VM_ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!point) {
    VM &vm = GetVM();
    vm.AS3_VM_ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  unsigned long table[4][256];
  unsigned long *channels[4];
  fl::Array *arrays[4];
  for (unsigned i = 0; i < 4; ++i) {
    if (i >= argc - 3) {
      channels[i] = 0;
      continue;
    }
    arrays[i] = static_cast<fl::Array *>(argv[i + 3].object);
    fl::Array *array = arrays[i];
    if (!array) {
      channels[i] = 0;
      continue;
    }
    channels[i] = table[i];
    for (unsigned j = 0; j < 256; ++j) {
      const Value &v = array->data.At(j);
      v.Convert2UInt32(channels[i][j]);
    }
  }
  Render::DrawableImage *dst = getDrawableImageFromBitmapData(this);
  Render::DrawableImage *src = getDrawableImageFromBitmapData(bitmap);
  if (dst && src) {
    Render::Point<long> dest(long(point->x), long(point->y));
    Render::Rect<long> bounds = {long(rect->x), long(rect->y),
                                 long(rect->x + rect->width),
                                 long(rect->y + rect->height)};
    dst->PaletteMap(src, bounds, dest, channels);
  } else {
    VM &vm = GetVM();
    vm.AS3_VM_ThrowArgumentError(VM::Error(VM::InvalidBitmap, vm));
  }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142261010

// @f4 0x142262690
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scale9GridSet   as3_obj_display_displayobject.cpp:650
namespace f4m_1422626a0 {
// src: PC_PDB_2019 0x1422626a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scale9GridSet (the AS3 DisplayObject.scale9Grid
// setter): converts the rectangle from pixels to twips and hands it to the display object; null clears the grid.

namespace Scaleform
{
    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }

        C* pObject;
    };

namespace Render
{
    // src: Scaleform SDK (RectData<T> / Rect<T>, reduced; 16-byte aligned so a cleared rect is one SSE store)
    template <class T>
    struct __declspec(align(16)) RectData
    {
        T x1, y1, x2, y2;
    };

    template <class T>
    class Rect : public RectData<T>
    {
    public:
        Rect() {}

        void Clear() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
        void SetWidth(T w) { this->x2 = this->x1 + w; }
        void SetHeight(T h) { this->y2 = this->y1 + h; }
    };

    typedef Rect<float> RectF;
}

namespace GFx
{
    // src: Scaleform SDK (PixelsToTwips)
    template <class T>
    inline T PixelsToTwips(T pixels) { return T(pixels * 20); }

    // src: shared symbol map + vtable order (GFx::DisplayObjectBase, virtuals up to SetScale9Grid)
    class DisplayObjectBase
    {
    public:
        virtual ~DisplayObjectBase();
        virtual void CreateRenderNode();
        virtual void GetMatrix();
        virtual void SetMatrix();
        virtual void GetMatrix3D();
        virtual void SetMatrix3D();
        virtual void GetProjectionMatrix3D();
        virtual void SetProjectionMatrix3D();
        virtual void ClearProjectionMatrix3D();
        virtual void GetViewMatrix3D();
        virtual void SetViewMatrix3D();
        virtual void ClearViewMatrix3D();
        virtual void UpdateViewAndPerspective();
        virtual void UpdateTransform3D();
        virtual void Has3D();
        virtual void GetBlendMode();
        virtual void SetBlendMode();
        virtual void GetRatio();
        virtual void SetRatio();
        virtual void SetScale9Grid(const Render::RectF& gr);
    };

    class DisplayObject : public DisplayObjectBase
    {
    };

namespace AS3
{
    class Value;

namespace Instances
{
namespace fl_geom
{
    // src: PC_PDB_2019 (Instances::fl_geom::Rectangle, fields only)
    class Rectangle
    {
    public:
        char unk00[0x40];
        double height;   // 40
        double width;    // 48
        double x;        // 50
        double y;        // 58
    };
}

namespace fl_display
{
    // src: PC_PDB_2019 (Instances::fl_display::DisplayObject, fields this function uses)
    class DisplayObject
    {
    public:
        void scale9GridSet(const Value& result, fl_geom::Rectangle* value);

        char unk00[0x60];
        Ptr<GFx::DisplayObject> pDispObj;   // 60
    };

    void DisplayObject::scale9GridSet(const Value& result, fl_geom::Rectangle* value)
    {
        Render::RectF sg;
        if (value)
        {
            sg.x1 = PixelsToTwips(float(value->x));
            sg.y1 = PixelsToTwips(float(value->y));
            sg.SetWidth(PixelsToTwips(float(value->width)));
            sg.SetHeight(PixelsToTwips(float(value->height)));
            pDispObj->SetScale9Grid(sg);
        }
        else
        {
            sg.Clear();
            pDispObj->SetScale9Grid(sg);
        }
    }
}
}
}
}
}
}   // namespace f4m_1422626a0

// @f4 0x142262f10
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scrollRectSet   as3_obj_display_displayobject.cpp:740
namespace f4m_142262f20 {
namespace Scaleform {
template<class T> class Ptr {
    T* pObject;
public:
    T* operator->() const { return pObject; }
};
namespace Render {
template<class T> struct Size {
    T Width, Height;
    Size(T width, T height) : Width(width), Height(height) {}
};
template<class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {
public:
    Rect(T x, T y, const Size<T>& size) {
        this->x1 = x;
        this->y1 = y;
        this->x2 = x + size.Width;
        this->y2 = y + size.Height;
    }
};
}
namespace GFx {
class DisplayObject {
public:
    void SetScrollRect(const Render::Rect<double>* rect);
};
namespace AS3 {
class Value;
template<class T> class SPtr { T* pObject; };
template<int Stat> class PtrReleaseProxy;
namespace Instances {
namespace fl { class Object { char storage[64]; }; }
namespace fl_events { class EventDispatcher : public fl::Object { char dispatcherData[24]; }; }
namespace fl_geom {
class Rectangle : public fl::Object {
public:
    double height, width, x, y;
};
}
namespace fl_display {
class LoaderInfo;
class DisplayObject : public fl_events::EventDispatcher {
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;
public:
    void scrollRectSet(const Value& result, fl_geom::Rectangle* value);
};

// src: PC_PDB_2019 0x142262f20
void DisplayObject::scrollRectSet(const Value&, fl_geom::Rectangle* value) {
    if (value) {
        const double twipsPerPixel = 20.0;
        Render::Rect<double> r(value->x * twipsPerPixel, value->y * twipsPerPixel,
            Render::Size<double>(value->width * twipsPerPixel, value->height * twipsPerPixel));
        pDispObj->SetScrollRect(&r);
    } else {
        pDispObj->SetScrollRect(0);
    }
}
}
}
}
}
}
}   // namespace f4m_142262f20

// @f4 0x142264790
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::transformSet   as3_obj_display_displayobject.cpp:785
namespace f4m_1422647a0 {
namespace Scaleform {
namespace Render {
class Cxform;
template <class T> class Matrix2x4;
template <class T> class __declspec(align(16)) Matrix3x4 {
public:
    T M[3][4];
    Matrix3x4()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = T(1);
        M[1][1] = T(1);
        M[2][2] = T(1);
    }
};
template <class T> class __declspec(align(16)) Matrix4x4 {
public:
    T M[4][4];
    Matrix4x4()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = T(1);
        M[1][1] = T(1);
        M[2][2] = T(1);
        M[3][3] = T(1);
    }
};

struct TreeNodeData {
    unsigned char refAndState[10];
    unsigned short Flags;
    enum { Matrix3DBit = 9 };
    bool Is3D() const { return ((Flags >> Matrix3DBit) & 1) != 0; }
};
struct ContextEntry;
struct ContextEntryTable {
    unsigned char header[0x28];
    TreeNodeData* data[73];
};
struct ContextEntry {
    unsigned char storage[0x38];

    const TreeNodeData* GetNativeData() const;
};
struct ContextEntryPage {
    unsigned char header[0x20];
    ContextEntryTable* nativeTable;
    void* displayTable;
    void* context;
    ContextEntry entries[72];
};
inline const TreeNodeData* ContextEntry::GetNativeData() const
{
    const ContextEntryPage* page = reinterpret_cast<const ContextEntryPage*>(
        reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    unsigned index = static_cast<unsigned>(this - page->entries);
    return page->nativeTable->data[index];
}
}

namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual void Restart();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);

    const Render::Cxform& GetCxform() const;
    void SetCxform(const Render::Cxform&);

    bool Is3D() const { return pRenNode && pRenNode->GetNativeData()->Is3D(); }

private:
    unsigned char displayState[0x40];
    Render::ContextEntry* pRenNode;
};

namespace AS3 {
class Value;
namespace Instances {
namespace fl_geom {
class Transform {
public:
    unsigned char objectBase[0x40];
    DisplayObjectBase* pDispObj;
};
}
namespace fl_display {
class DisplayObject {
public:
    void transformSet(const Value&, fl_geom::Transform* transform);
private:
    unsigned char objectBase[0x60];
    DisplayObjectBase* pDispObj;
};

// src: PC_PDB_2019 0x1422647a0
void DisplayObject::transformSet(const Value&, fl_geom::Transform* transform)
{
    DisplayObjectBase* destination = pDispObj;
    destination->SetCxform(transform->pDispObj->GetCxform());
    destination = pDispObj;
    if (destination->Is3D())
        destination->SetMatrix3D(transform->pDispObj->GetMatrix3D());
    else
        destination->SetMatrix(transform->pDispObj->GetMatrix());

    Render::Matrix3x4<float> view;
    if (transform->pDispObj->GetViewMatrix3D(&view, false))
        pDispObj->SetViewMatrix3D(view);

    Render::Matrix4x4<float> projection;
    if (transform->pDispObj->GetProjectionMatrix3D(&projection, false))
        pDispObj->SetProjectionMatrix3D(projection);
}
}
}
}
}
}
}   // namespace f4m_1422647a0
