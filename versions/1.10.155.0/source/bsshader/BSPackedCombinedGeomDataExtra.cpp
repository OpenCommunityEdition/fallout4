#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include <string.h>
#include <stddef.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <type_traits>

// @f4 0x142843070
// BSPackedCombinedGeomDataExtra::LinkObject   bspackedcombinedgeomdataextra.cpp:1516
namespace f4m_142843080 {
class NiStream;

class BSPackedCombinedGeomDataExtra {
public:
    virtual void LinkObject(NiStream& stream);
};

// src: RTTI identifies the owner. The modding community documents this NiObject slot.
void BSPackedCombinedGeomDataExtra::LinkObject(NiStream& stream)
{
}
}   // namespace f4m_142843080

// @f4 0x142843080
// BSPackedCombinedGeomDataExtra::RegisterStreamables   bspackedcombinedgeomdataextra.cpp:1526
namespace f4m_142843090 {
void NiExtraData_RegisterStreamables();

void BSPackedCombinedGeomDataExtra_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_142843090

// @f4 0x142843090
// BSPackedCombinedGeomDataExtra::SaveBinary   bspackedcombinedgeomdataextra.cpp:1366
namespace f4m_1428430a0 {
// src: PC_PDB_2019 0x1428430a0
class NiBinaryStream {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual unsigned __int64 Write(const void* p, unsigned __int64 n);
    unsigned __int64 m_pos;
};
class NiStream {
public:
    char pad[0x3a0];
    NiBinaryStream* m_pkFile;
};
class NiExtraData {
public:
    virtual void e0();
    void SaveBinary(NiStream& arStream);
    char pad[0x10];
};
class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
    virtual void SaveBinary(NiStream& arStream);
    char mapA[0x30];
    char mapB[0x30];
    char arr[0x10];
    unsigned int arrSize;
    unsigned int padA;
    unsigned __int64 f90;
    unsigned int f98, f9c, fa0, fa4;
};
extern "C" void BSTScatterTableBase_ForEachImpl(void* map, void* closure);

__forceinline static void StreamWrite(NiStream& s, const void* p, unsigned __int64 n)
{
    NiBinaryStream* f = s.m_pkFile;
    f->m_pos += f->Write(p, n);
}

struct SaveClosure {
    BSPackedCombinedGeomDataExtra* self;
    NiStream** ps;
};

void BSPackedCombinedGeomDataExtra::SaveBinary(NiStream& arStream)
{
    NiExtraData::SaveBinary(arStream);
    StreamWrite(arStream, &f90, 8);
    StreamWrite(arStream, &f98, 4);
    StreamWrite(arStream, &f9c, 4);
    StreamWrite(arStream, &fa0, 4);
    StreamWrite(arStream, &fa4, 4);
    union { unsigned int count; NiStream* ps; } slot;
    slot.count = arrSize;
    StreamWrite(arStream, &slot.count, 4);
    slot.ps = &arStream;
    SaveClosure c;
    c.self = this;
    c.ps = &slot.ps;
    BSTScatterTableBase_ForEachImpl(&mapB[8], &c);
}
}   // namespace f4m_1428430a0

// @f4 0x1428431b0
// BSPackedCombinedGeomDataExtra::IsEqual   bspackedcombinedgeomdataextra.cpp:1534
namespace f4m_1428431c0 {
class BSPackedCombinedGeomDataExtra;

bool BSPackedCombinedGeomDataExtra_IsEqual(const BSPackedCombinedGeomDataExtra*)
{
    return false;
}
}   // namespace f4m_1428431c0

// @f4 0x1428431c0
// BSPackedCombinedGeomDataExtra::CreateObject   bspackedcombinedgeomdataextra.cpp:1361
namespace f4m_1428431d0 {
extern "C" {
    extern int DAT_1438cce00;
    extern int DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, unsigned long b, unsigned long c, unsigned long d);
    void* BSPackedCombinedGeomDataExtra_ctor(void* a);
}

// Thread-local guard slot (TLS template offset 0x9c0).
// src: reasoned name - guards a resource-manager lookup with a thread-local value.
extern "C" __declspec(thread) int etMemContextS;

struct Guard {
    int value;
    __forceinline Guard(int v) : value(etMemContextS) { etMemContextS = v; }
    __forceinline ~Guard() { etMemContextS = value; }
};

void* BSPackedCombinedGeomDataExtra_CreateObject()
{
    Guard oldGuard(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* block = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, 0);
    if (block) {
        void* r = BSPackedCombinedGeomDataExtra_ctor(block);
        return r;
    }
    return 0;
}
}   // namespace f4m_1428431d0

// @f4 0x142843250
// BSPackedCombinedGeomDataExtra::~BSPackedCombinedGeomDataExtra   bspackedcombinedgeomdataextra.cpp:40
namespace f4m_142843260 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();

static __forceinline void MemoryFree(void *apMem) throw() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), apMem, false);
}

namespace BSStaticTriShapeDB {
struct CpuBuffer;
void DecRef(CpuBuffer *apShape) throw();
}
namespace BSGraphics {
class TriShape;
}

class BSTAlignedHeapArrayAllocatorBase {
public:
  void Deallocate() throw();
  void *data;
  unsigned int capacity;
};
extern void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase *self) throw();

struct CombinedElementArray {
  BSTAlignedHeapArrayAllocatorBase allocator;
  BSTArrayBase base;
  ~CombinedElementArray() throw() {
    if (allocator.data) {
      allocator.Deallocate();
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTAlignedHeapArrayAllocatorBase_dtor(&allocator);
  }
  static void operator delete(void *apMem) throw() { MemoryFree(apMem); }
};

template <class Key> struct ScatterTable {
  struct Entry {
    Key key;
    unsigned int value;
    Entry *next;
  };
  unsigned int pad00;
  unsigned int capacity;
  unsigned int free;
  unsigned int good;
  Entry *sentinel;
  void *allocatorPad;
  Entry *entries;

  template <class F> __forceinline void Clear(F aFunctor) throw() {
    Entry *pEntry = entries;
    if (pEntry) {
      for (unsigned int n = capacity; n;) {
        --n;
        if (pEntry->next) {
          aFunctor(*pEntry);
          pEntry->next = 0;
        }
        ++pEntry;
      }
      MemoryFree(entries);
      capacity = 0;
      entries = 0;
    } else {
      capacity = 0;
    }
    free = 0;
    good = 0;
  }
};

extern void BSTScatterTableBase_dtor(ScatterTable<BSStaticTriShapeDB::CpuBuffer *> *self) throw();
extern void BSTScatterTableBase_dtor_2(ScatterTable<BSGraphics::TriShape *> *self) throw();

struct CpuBufferMap {
  void *hashPolicy;
  ScatterTable<BSStaticTriShapeDB::CpuBuffer *> table;
  ~CpuBufferMap() throw() { BSTScatterTableBase_dtor(&table); }
};
struct TriShapeMap {
  void *hashPolicy;
  ScatterTable<BSGraphics::TriShape *> table;
  ~TriShapeMap() throw() { BSTScatterTableBase_dtor_2(&table); }
};

class TriShapeOwner {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void ReleaseTriShape(BSGraphics::TriShape *apShape) throw();
};
extern TriShapeOwner *IRendererResourceManager_pInstance;

class NiExtraData {
public:
  virtual ~NiExtraData();
  char extraData[0x10];
};

class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
  struct ShapeData {
    CombinedElementArray *pElements;
    unsigned int data[8];
  };
  struct ShapeDataArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ShapeData &operator[](unsigned int i) const throw() {
      return static_cast<ShapeData *>(allocator.data)[i];
    }
    ~ShapeDataArray() throw() {
      if (allocator.data) {
        allocator.Deallocate();
        base.size = 0;
      }
      BSTArrayBase_dtor(&base);
      BSTArrayHeapAllocator_dtor(&allocator);
    }
  };

  virtual ~BSPackedCombinedGeomDataExtra();

  CpuBufferMap DataMap;
  TriShapeMap SrcDataMap;
  ShapeDataArray ShapeDataA;
  unsigned __int64 uiVertexDesc;
  unsigned int uiTotalVerts;
  unsigned int uiTotalPrims;
  float fExtraLeafAnimDatas[2];
  bool bOwnShapeData;
};

// src: PC_PDB_2019 0x142843260
BSPackedCombinedGeomDataExtra::~BSPackedCombinedGeomDataExtra() {
  DataMap.table.Clear(
      [this](ScatterTable<BSStaticTriShapeDB::CpuBuffer *>::Entry &arEntry) {
        unsigned int uiIndex = arEntry.value;
        if (bOwnShapeData)
          BSStaticTriShapeDB::DecRef(arEntry.key);
        delete ShapeDataA[uiIndex].pElements;
      });
  SrcDataMap.table.Clear(
      [this](ScatterTable<BSGraphics::TriShape *>::Entry &arEntry) {
        if (bOwnShapeData)
          IRendererResourceManager_pInstance->ReleaseTriShape(arEntry.key);
      });
}
}   // namespace f4m_142843260

// @f4 0x142845510
// BSPackedCombinedGeomDataExtra::ShouldUseMergeInstancing   bspackedcombinedgeomdataextra.cpp:141
namespace f4m_142845520 {
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* item) : current(item) {}
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
private:
    const T* current;
};

class BSPackedCombinedGeomDataExtra {
public:
    struct ShapeData {
        struct InstanceArray : BSTArrayHeapAllocator, BSTArrayBase {};
        InstanceArray* instances;
        unsigned int triangleCounts[3];
        unsigned int indexOffsets[3];
        unsigned int vertexCount;
    };
    struct ShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
        typedef BSTArrayConstIterator<ShapeData> Iterator;
        Iterator begin() const
        {
            if (!size)
                return Iterator(0);
            return Iterator(static_cast<const ShapeData*>(data));
        }
        Iterator end() const
        {
            if (!size)
                return Iterator(0);
            return Iterator(static_cast<const ShapeData*>(data) + size);
        }
    };

    bool ShouldUseMergeInstancing() const;
};

// src: PC_PDB_2019 0x142845520
bool BSPackedCombinedGeomDataExtra::ShouldUseMergeInstancing() const
{
    const char* extra = reinterpret_cast<const char*>(this);
    const unsigned int vertexCount = *reinterpret_cast<const unsigned int*>(extra + 0x98);
    const unsigned int triangleCount = *reinterpret_cast<const unsigned int*>(extra + 0x9c);
    if (vertexCount < 64 || triangleCount < 96)
        return false;

    const ShapeArray& shapes = *reinterpret_cast<const ShapeArray*>(extra + 0x78);
    for (const ShapeData& shape : shapes) {
        if (shape.instances->size > 1)
            return true;
    }
    return false;
}
}   // namespace f4m_142845520

// @f4 0x142845570
// BSPackedCombinedGeomDataExtra::CountShapes   bspackedcombinedgeomdataextra.cpp:1540
namespace f4m_142845580 {
struct ShapeSrc_142845580
{
    char pad00[0x10];
    uint32_t uiCount;
};

struct ShapeData_142845580
{
    ShapeSrc_142845580* pShape;
    uint32_t uiNum[3];
    char pad14[0x14];
};

struct ShapeArray_142845580
{
    ShapeData_142845580* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    struct iterator
    {
        ShapeData_142845580* p;
        iterator(ShapeData_142845580* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        const ShapeData_142845580& operator*() const { return *p; }
    };
    iterator begin() const { return iterator(!size ? 0 : data); }
    iterator end() const { return iterator(!size ? 0 : data + size); }
};

class BSPackedCombinedGeomDataExtra
{
public:
    unsigned int CountShapes() const;

    char pad00[0x78];
    ShapeArray_142845580 ShapeDataA;
};

// src: PC_PDB_2019 0x142845580
unsigned int BSPackedCombinedGeomDataExtra::CountShapes() const
{
    unsigned int uiCount = 0;
    for (unsigned int i = 0; i < 3; ++i)
    {
        for (const ShapeData_142845580& d : ShapeDataA)
        {
            if (d.uiNum[i] > 0)
                uiCount += d.pShape->uiCount;
        }
    }
    return uiCount;
}
}   // namespace f4m_142845580

// @f4 0x1428455f0
// BSPackedCombinedGeomDataExtra::CalculateBestIndexAlignment   bspackedcombinedgeomdataextra.cpp:102
namespace f4m_142845600 {
struct ShapeSource {
    char pad[16];
    unsigned int uiIndexCount;
};

class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
    struct ShapeData {
        ShapeSource* pSource;
        unsigned int uiIndexCounts[3];
        char pad[20];
    };

    template <class T>
    struct Array {
        T* pData;
        unsigned int uiCapacity;
        unsigned int uiPad;
        unsigned int uiSize;
        struct const_iterator {
            const T* p;
            const_iterator(const T* ap) : p(ap) {}
            const T& operator*() const { return *p; }
            const_iterator& operator++() { ++p; return *this; }
            bool operator!=(const const_iterator& r) const { return p != r.p; }
        };
        const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
        const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }
    };

    unsigned int CalculateBestIndexAlignment() const;

    char DataMap[48];
    char SrcDataMap[48];
    Array<ShapeData> ShapeDataA;
    unsigned __int64 uiVertexDesc;
    unsigned int uiTotalVerts;
    unsigned int uiTotalPrims;
    float fExtraLeafAnimDatas[2];
    bool bOwnShapeData;
};

// src: PC_PDB_2019 0x142845600
unsigned int BSPackedCombinedGeomDataExtra::CalculateBestIndexAlignment() const
{
    unsigned int uiTotalWeight = 0;
    unsigned int uiWeightedAlign = 0;
    unsigned int uiMinAlign = 16;

    for (unsigned int uiLOD = 0; uiLOD < 3; ++uiLOD) {
        for (const ShapeData& kData : ShapeDataA) {
            unsigned int uiCount = kData.uiIndexCounts[uiLOD];
            if (uiCount) {
                unsigned int uiWeight = kData.pSource->uiIndexCount;
                uiTotalWeight += uiWeight;
                // Pick the largest alignment that pads no more than the minimum one does.
                unsigned int uiBaseWaste = ((uiCount - 1) / uiMinAlign + 1) * uiMinAlign - uiCount;
                unsigned int uiAlign = uiMinAlign;
                do {
                    uiAlign *= 2;
                } while (((uiCount - 1) / uiAlign + 1) * uiAlign - uiCount <= uiBaseWaste);
                uiWeightedAlign += (uiAlign / 2) * uiWeight;
            }
        }
    }

    unsigned int uiAverage = uiWeightedAlign / uiTotalWeight;
    unsigned int uiResult = uiMinAlign;
    if (uiAverage > uiResult) {
        do {
            uiResult *= 2;
        } while (uiResult < uiAverage);
    }
    if (uiResult < 32 && uiTotalPrims > 0x800)
        uiResult = 32;
    return uiResult;
}
}   // namespace f4m_142845600

// @f4 0x142845710
// BSPackedSharedGeometryBuilder::BSPackedSharedGeometryBuilder   bspackedcombinedgeomdataextra.cpp:1563
namespace f4m_142845720 {
extern "C" void BSStaticTriShapeDB_Builder_ctor(void* self, void* a2, uint8_t a3);
extern "C" void BSSystemFile_ctor(void* self, void* a2);
extern "C" void* DAT_143097dd8;

extern "C" void* BSPackedSharedGeometryBuilder_ctor(void* self, void* a2, void* a3, uint8_t a4)
{
    BSStaticTriShapeDB_Builder_ctor(self, a3, a4);
    *(void**)self = &DAT_143097dd8;
    BSSystemFile_ctor(reinterpret_cast<uint8_t*>(self) + 0x90, a2);
    return self;
}
}   // namespace f4m_142845720

// @f4 0x142845760
// BSPackedSharedGeometryBuilder::BSPackedSharedGeometryBuilder   bspackedcombinedgeomdataextra.cpp:1571
namespace f4m_142845770 {
struct Member90
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x88];
	Member90 k90;
};
void BSStaticTriShapeDB_Builder_ctor_2(Object* apThis);
extern void* DAT_143097dd8[];
void BSSystemFile_ctor_2(void* apThis);

Object* BSPackedSharedGeometryBuilder_ctor_2(Object* apThis)
{
	BSStaticTriShapeDB_Builder_ctor_2(apThis);
	apThis->pVtable = DAT_143097dd8;
	BSSystemFile_ctor_2(&apThis->k90);
	return apThis;
}
}   // namespace f4m_142845770

// @f4 0x1428457a0
// BSPackedSharedGeometryBuilder::~BSPackedSharedGeometryBuilder   bspackedcombinedgeomdataextra.cpp:1575
namespace f4m_1428457b0 {
typedef unsigned __int64 FilePosition;
struct BSSystemFile {
  unsigned state;
  void setStatus(unsigned code) { state = (state & 0x80000000u) | code; }
  void *file;
};
extern int BSSystemFile_DoWrite(BSSystemFile *, const void *, FilePosition, FilePosition &);
extern void BSSystemFile_dtor(BSSystemFile *);
extern const void *DAT_143097dd8[];
struct PackedGeometry {
  void *source;
  unsigned header[5];
  unsigned allocationSize;
  unsigned dataSize;
  unsigned vertexFormat;
  unsigned char data[1];
};
struct GeometryPage {
  PackedGeometry *entries[1024];
  GeometryPage *next;
};
struct GeometryCursor {
  PackedGeometry **entry;
  GeometryPage *page;
  GeometryCursor(PackedGeometry **p, GeometryPage *owner) : entry(p), page(owner) {}
  void advance() {
    ++entry;
    if (entry >= page->entries + 1024) {
      page = page->next;
      if (page) entry = page->entries;
    }
  }
};
struct BSPackedSharedGeometryBuilder {
  const void **methods;
  GeometryPage *firstPage;
  void *pageAllocator;
  GeometryPage *lastPage;
  void *pageStorage;
  PackedGeometry **last;
  PackedGeometry **first;
  unsigned count;
  char builderState[0x4d];
  bool skipWrite;
  BSSystemFile output;
  PackedGeometry **endEntry() const {
    PackedGeometry **cursor = last;
    if (lastPage && cursor >= lastPage->entries + 1024 && lastPage->next)
      cursor = lastPage->next->entries;
    return cursor;
  }
  GeometryCursor begin() const {
    return first == last ? GeometryCursor(endEntry(), 0) : GeometryCursor(firstPage ? first : 0, firstPage);
  }
  void write(const void *data, FilePosition size, FilePosition &written) {
    int result = BSSystemFile_DoWrite(&output, data, size, written);
    output.setStatus(result);
  }
};
extern void BSStaticTriShapeDB_Builder_dtor(BSPackedSharedGeometryBuilder *);
void BSPackedSharedGeometryBuilder_dtor(BSPackedSharedGeometryBuilder *builder) {
  builder->methods = DAT_143097dd8;
  if (!builder->skipWrite) {
    struct FileHeader { unsigned signature, count; };
    FileHeader header = {0x67737062, builder->count};
    FilePosition written = 0;
    builder->write(&header, sizeof(header), written);
    for (GeometryCursor it = builder->begin(), end(builder->endEntry(), 0);
         it.entry != end.entry; it.advance()) {
      builder->write((*it.entry)->header, sizeof((*it.entry)->header), written);
    }
    for (GeometryCursor it = builder->begin(), end(builder->endEntry(), 0);
         it.entry != end.entry; it.advance()) {
      PackedGeometry *geometry = *it.entry;
      builder->write(geometry->data, geometry->dataSize, written);
    }
  }
  BSSystemFile_dtor(&builder->output);
  BSStaticTriShapeDB_Builder_dtor(builder);
}
}   // namespace f4m_1428457b0

// @f4 0x1428459e0
// BSPackedSharedGeometryBuilder::Build   bspackedcombinedgeomdataextra.cpp:1599
namespace f4m_1428459f0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Slot_1428459f0
{
    void* value;

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
};

struct Source_1428459f0
{
    char pad00[0x50];
    char sub50[0x38];
    uint32_t count;             // 0x88
    char pad8c[0xb0 - 0x8c];
    Slot_1428459f0* slots;      // 0xb0
};

struct Capture_1428459f0
{
    Source_1428459f0* source;
    struct Capture_1428459f0* self;
    void* owner;
    uint8_t* failed;
    Source_1428459f0* source2;
    int* counter;
};

class Owner_1428459f0
{
public:
    char pad00[0xa0];
    bool ok;                    // 0xa0

    void BSPackedSharedGeometryBuilder_Build(Source_1428459f0* src);
};

void BSTScatterTableBase_ForEachImpl_2(void* sub, Capture_1428459f0* capture);

void Owner_1428459f0::BSPackedSharedGeometryBuilder_Build(Source_1428459f0* src)
{
    src->slots = new Slot_1428459f0[src->count];
    int counter = 0;
    uint8_t failed = 0;
    Capture_1428459f0 capture;
    capture.failed = &failed;
    capture.counter = &counter;
    capture.owner = this;
    capture.source2 = src;
    capture.source = src;
    capture.self = (Capture_1428459f0*)&capture.owner;
    BSTScatterTableBase_ForEachImpl_2(src->sub50, &capture);
    ok = failed == 0;
}
}   // namespace f4m_1428459f0

// @f4 0x1428461f0
// BSPackedCombinedSharedGeomDataExtra::LinkObject   bspackedcombinedgeomdataextra.cpp:1813
namespace f4m_142846200 {
class NiStream;

class BSPackedCombinedSharedGeomDataExtra {
public:
    virtual void LinkObject(NiStream& stream);
};

// src: RTTI identifies the owner. The modding community documents this NiObject slot.
void BSPackedCombinedSharedGeomDataExtra::LinkObject(NiStream& stream)
{
}
}   // namespace f4m_142846200

// @f4 0x142846200
// BSPackedCombinedSharedGeomDataExtra::RegisterStreamables   bspackedcombinedgeomdataextra.cpp:1823
namespace f4m_142846210 {
void NiExtraData_RegisterStreamables();

void BSPackedCombinedSharedGeomDataExtra_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_142846210

// @f4 0x142846210
// BSPackedCombinedSharedGeomDataExtra::SaveBinary   bspackedcombinedgeomdataextra.cpp:1641
namespace f4m_142846220 {
typedef uint64_t (*vt_t)(int64_t, void*, uint64_t);

void NiExtraData_SaveBinary();
void BSTScatterTableBase_ForEachImpl_3(void*, void*);

void BSPackedCombinedSharedGeomDataExtra_SaveBinary(int64_t a1, int64_t a2)
{
    struct Inner { void* a; void* b; };
    struct Outer { void* a; Inner* p; };
    int64_t* pl1;
    int64_t l2;
    int count;
    Inner inner;
    Outer outer;

    NiExtraData_SaveBinary();
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0x90), 8));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(0x3a0 + a2);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0x98), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0x9c), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0xa0), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0xa4), 4));
    pl1[1] = pl1[1] + l2;
    count = *(int32_t*)(a1 + 0x88);
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, &count, 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    uint32_t n = *(uint32_t*)(a1 + 0x88);
    void* buf = *(void**)(a1 + 0xb0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, buf, n * 8));
    pl1[1] = pl1[1] + l2;
    inner.a = (void*)a1;
    inner.b = (void*)a2;
    outer.a = (void*)a1;
    outer.p = &inner;
    BSTScatterTableBase_ForEachImpl_3((void*)(a1 + 0x50), &outer);
}
}   // namespace f4m_142846220

// @f4 0x142846360
// BSPackedCombinedSharedGeomDataExtra::IsEqual   bspackedcombinedgeomdataextra.cpp:1831
namespace f4m_142846370 {
class BSPackedCombinedSharedGeomDataExtra;

bool BSPackedCombinedSharedGeomDataExtra_IsEqual(const BSPackedCombinedSharedGeomDataExtra*)
{
    return false;
}
}   // namespace f4m_142846370

// @f4 0x142846430
// BSPackedCombinedSharedGeomDataExtra::BSPackedCombinedSharedGeomDataExtra   bspackedcombinedgeomdataextra.cpp:1625
namespace f4m_142846440 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 uiValue;
};
extern void* DAT_143097de8[];
void BSPackedCombinedGeomDataExtra_ctor(Object* apThis);

Object* BSPackedCombinedSharedGeomDataExtra_ctor(Object* apThis)
{
	BSPackedCombinedGeomDataExtra_ctor(apThis);
	apThis->pVtable = DAT_143097de8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_142846440

// @f4 0x142846470
// BSPackedCombinedSharedGeomDataExtra::~BSPackedCombinedSharedGeomDataExtra   bspackedcombinedgeomdataextra.cpp:1629
namespace f4m_142846480 {
extern "C" void* DAT_143097de8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSPackedCombinedGeomDataExtra_dtor(void* self);

struct BSPackedCombinedSharedGeomDataExtra_142846480 {
    void* vtable;
    uint8_t unk08[0xa8];
    void* ptr0b0;
};

extern "C" void BSPackedCombinedSharedGeomDataExtra_dtor(BSPackedCombinedSharedGeomDataExtra_142846480* self)
{
    void* p = self->ptr0b0;
    self->vtable = &DAT_143097de8;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    BSPackedCombinedGeomDataExtra_dtor(self);
}
}   // namespace f4m_142846480

// @f4 0x1428464f0
// <lambda_39f59bf97055abac54645ec16e0165c5>::operator()   bspackedcombinedgeomdataextra.cpp:42
namespace f4m_142846500 {
extern "C" void BSStaticTriShapeDB_DecRef(void* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* other);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_142846500 {
    uint8_t unk00[0x78];
    void** unk78;
};

struct Entry_142846500 {
    void* unk00;
    uint8_t unk08[8];
    uint32_t unk10;
};

extern "C" int lambda_39f59bf9_op_call(Cls_142846500* self, void* a2, uint32_t index)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(vtbl) + 0xa8) != 0) {
        BSStaticTriShapeDB_DecRef(a2);
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    uint64_t idx = static_cast<uint64_t>(index) * 5;
    void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(vtbl2) + 0x78);
    Entry_142846500* entry = reinterpret_cast<Entry_142846500*>(table[idx]);
    if (entry != nullptr) {
        if (entry->unk00 != nullptr) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(entry);
            entry->unk10 = 0;
        }
        BSTArrayBase_dtor(&entry->unk10);
        BSTAlignedHeapArrayAllocatorBase_dtor(entry);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
    }
    return 1;
}
}   // namespace f4m_142846500

// @f4 0x1428465b0
// <lambda_ac2aa2e0ed06e89755ed7227f0082676>::operator()   bspackedcombinedgeomdataextra.cpp:50
namespace f4m_1428465c0 {
class Service_1428465c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Notify();  // slot 7
};
extern Service_1428465c0* IRendererResourceManager_pInstance;
struct Object_1428465c0 {
    char pad00[0xa8];
    bool active;  // A8
};

// Calls slot 7 of the service at 0x145c08f08 when the object is active; answers 1.
uint32_t lambda_ac2aa2e0_op_call(Object_1428465c0** holder)
{
    if ((*holder)->active) {
        IRendererResourceManager_pInstance->Notify();
    }
    return 1;
}
}   // namespace f4m_1428465c0

// @f4 0x142846650
// `anonymous namespace'::UpdatePropertyMaterialForColor   bspackedcombinedgeomdataextra.cpp:92
namespace f4m_142846660 {
struct Data_142846660 {
    char pad00[0x30];
    int32_t state;   // 30
    char pad34[0x84];
    float weight;    // B8
};
class Object_142846660 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual int Kind();  // slot 54
    char pad08[0x50];
    Data_142846660* data;  // 58
};
void BSShaderProperty_SetMaterial(Object_142846660* object, Data_142846660* data, bool flag);

// For kind 8: runs BSShaderProperty_SetMaterial when the data's state is 0, then sets its weight to 1.
void UpdatePropertyMaterialForColor_f(Object_142846660* object)
{
    if (object->Kind() == 8) {
        if (object->data->state == 0) {
            BSShaderProperty_SetMaterial(object, object->data, true);
        }
        object->data->weight = 1.0f;
    }
}
}   // namespace f4m_142846660

// @f4 0x142846700
// <lambda_5b59a85519ed233dc8b2c44f554ac6fe>::operator()   bspackedcombinedgeomdataextra.cpp:189
namespace f4m_142846710 {
struct MeshStreams {
  const unsigned char *vertices;
  const unsigned short *indices;
};
struct MeshKey {
  const MeshStreams *source;
  unsigned short offset;
};
struct MeshIndexNode {
  MeshKey keys[4];
  MeshIndexNode *children[5];
  int used;
};
struct MeshInsertResult {
  MeshKey key;
  MeshIndexNode *right;
};
struct MeshInsertCount {
  unsigned short *base;
  int count;
};
struct MeshIndex;
extern MeshIndexNode *BSTObjectArenaScrapAlloc_Allocate(MeshIndex *, unsigned);
extern bool BSTBTreePolicy_InsertEntry(MeshIndex *, MeshIndexNode *, int &,
                          MeshInsertResult &, const MeshStreams *const &,
                          const unsigned short *, MeshInsertCount &, bool);
struct MeshIndex {
  void *allocator;
  int size, capacity;
  MeshIndexNode *root;
  MeshIndexNode *freeList;
  MeshIndexNode *allocate() {
    MeshIndexNode *node = freeList;
    if (node)
      freeList = node->children[0];
    else {
      node = BSTObjectArenaScrapAlloc_Allocate(this, 128);
      capacity += 4;
    }
    return node;
  }
};
struct MeshInstances {
  char metadata[0x10];
  unsigned count;
};
struct MeshPart {
  MeshInstances *instances;
  unsigned triangleCount[3], startIndex[3], vertexCount;
};
struct MeshOutput {
  const unsigned *level;
  MeshIndex *index;
  unsigned short *vertexBase;
  unsigned *sourceStride, *destStride;
  bool *interleaved;
  unsigned char **vertexOutput;
  unsigned *attributeOffset;
  unsigned *indexCount;
  unsigned short **indexOutput;
};
unsigned lambda_5b59a855_op_call(const MeshOutput &out, const MeshStreams *source,
                       const MeshPart &part) {
  if (part.triangleCount[*out.level] > 0) {
    unsigned short base = 0;
    const unsigned char *vertices = source->vertices;
    const unsigned short *indices = source->indices;
    bool added;
    {
      const MeshStreams *key = source;
      const unsigned short *value = out.vertexBase;
      MeshIndex &index = *out.index;
      if (!index.root) {
        MeshIndexNode *node = index.allocate();
        node->used = 0;
        index.root = node;
        node->children[0] = 0;
      }
      MeshIndexNode *old = index.root;
      int split;
      MeshInsertResult result;
      MeshInsertCount count;
      result.key.source = 0;
      result.key.offset = 0;
      result.right = 0;
      split = 0;
      count.base = &base;
      count.count = 1;
      added =
          BSTBTreePolicy_InsertEntry(&index, old, split, result, key, value, count, true);
      if (split) {
        MeshIndexNode *node = index.allocate();
        node->used = 1;
        node->children[0] = old;
        node->keys[0].source = result.key.source;
        node->keys[0].offset = result.key.offset;
        node->children[1] = result.right;
        index.root = node;
      }
      index.size += count.count;
    }
    bool reused = !added;
    if (!reused)
      base = *out.vertexBase;
    for (unsigned remaining = part.instances->count; remaining; --remaining) {
      unsigned n = part.vertexCount;
      if (!reused) {
        unsigned srcBytes = n * *out.sourceStride,
                 dstBytes = n * *out.destStride;
        if (*out.interleaved) {
          for (unsigned i = 0; i < n; ++i) {
            memcpy_s(*out.vertexOutput + (i * *out.destStride) +
                         *out.attributeOffset,
                     *out.sourceStride, vertices + i * *out.sourceStride,
                     *out.sourceStride);
          }
        } else {
          memcpy_s(*out.vertexOutput, srcBytes, vertices, srcBytes);
        }
        *out.vertexOutput += dstBytes;
        *out.vertexBase += static_cast<unsigned short>(n);
      }
      unsigned count = part.triangleCount[*out.level] * 3;
      *out.indexCount += count;
      unsigned first = part.startIndex[*out.level];
      for (unsigned i = 0; i < count; ++i)
        (*out.indexOutput)[i] =
            static_cast<unsigned short>(indices[first + i] + base);
      *out.indexOutput += count;
      base += static_cast<unsigned short>(n);
    }
  }
  return 1;
}
}   // namespace f4m_142846710

// @f4 0x142846a50
// <lambda_53e3c4f4cda987fbc02499e096156eee>::operator()   bspackedcombinedgeomdataextra.cpp:323
namespace f4m_142846a60 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiMatrix3 {
  float entry[3][4];
  NiPoint3 Rotate(const NiPoint3 &v) const {
    NiPoint3 r;
    r.x = v.x * entry[0][0] + v.y * entry[1][0] + v.z * entry[2][0];
    r.y = v.x * entry[0][1] + v.y * entry[1][1] + v.z * entry[2][1];
    r.z = v.x * entry[0][2] + v.y * entry[1][2] + v.z * entry[2][2];
    return r;
  }
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
struct NiBound {
  NiPoint3 center;
  float radius;
  NiBound &operator=(const NiBound &b) {
    float r = b.radius;
    center = b.center;
    radius = r;
    return *this;
  }
};
struct CombinedElement {
  NiTransform transform;
  NiBound bound;
  float scale;
  char pad[12];
};
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
  CombinedElement *begin() const { return size == 0 ? 0 : (CombinedElement *)data; }
  CombinedElement *end() const {
    return size == 0 ? 0 : (CombinedElement *)data + size;
  }
};
struct Entry {
  ElementArray *elements;
  unsigned counts[6];
  unsigned vertexCount;
  unsigned pad;
};
struct Combined {
  char pad0[0x78];
  Entry *entries;
  char pad1[0x98 - 0x80];
  unsigned vertexTotal;
};
struct Container {
  char pad[0x180];
  char bounds[16];
};

extern void NiBound_Merge(NiBound *self, const NiBound *pBound);
extern unsigned int BSTArray_Add(void *self, const NiBound &aValue);
extern void NiPoint3_TransformPoint(const NiPoint3 *self, const NiTransform &aTran,
                          NiPoint3 &aTransformedPoint);

struct FlagArray {
  void *pad;
  char *data;
};
struct Vec4 {
  float x, y, z, w;
};

struct lambda_53e3c4f4cda987fbc02499e096156eee {
  Combined *self;
  unsigned &base;
  FlagArray &done;
  bool &haveBound;
  NiBound &bound;
  Container *&container;
  NiPoint3 *&positions;
  unsigned &offset;
  NiPoint3 *&normals;
  bool &scaleAttr;
  Vec4 *&attr;
  unsigned operator()(void *__formal, unsigned aIndex) const;
};
// src: PC_PDB_2019 0x142846a60
unsigned lambda_53e3c4f4cda987fbc02499e096156eee::operator()(
    void *__formal, unsigned aIndex) const {
  Entry &entry = self->entries[aIndex];
  if (entry.counts[base] > 0 && !done.data[aIndex]) {
    unsigned count = entry.vertexCount;
    for (CombinedElement &element : *entry.elements) {
      CombinedElement *e = &element;
      if (haveBound) {
        NiBound_Merge(&bound, &e->bound);
      } else {
        bound = e->bound;
        haveBound = true;
      }
      if (container)
        BSTArray_Add(container->bounds, e->bound);
      float scale = e->scale;
      for (unsigned i = 0; i < count; ++i) {
        NiPoint3 p;
        NiPoint3_TransformPoint(&positions[offset + i], e->transform, p);
        positions[offset + i] = p;
        normals[offset + i] = e->transform.rotate.Rotate(normals[offset + i]);
        normals[self->vertexTotal + offset + i] =
            e->transform.rotate.Rotate(normals[self->vertexTotal + offset + i]);
        normals[offset + 2 * self->vertexTotal + i] =
            e->transform.rotate.Rotate(normals[offset + 2 * self->vertexTotal + i]);
        if (scaleAttr) {
          attr[offset + i].x *= scale;
          attr[offset + i].y *= scale;
          attr[offset + i].z *= scale;
        }
      }
      offset += count;
    }
    done.data[aIndex] = 1;
  }
  return 1;
}
}   // namespace f4m_142846a60

// @f4 0x1428473c0
// CreateNS_BSPackedCombinedGeomDataExtra::Create   bspackedcombinedgeomdataextra.cpp:1361
namespace f4m_1428473d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPackedCombinedGeomDataExtra_CreateObject();

void CreateNS_BSPackedCombinedGeomDataExtra_Create(void)
{
    BSPackedCombinedGeomDataExtra_CreateObject();
    return;
}
}   // namespace f4m_1428473d0

// @f4 0x1428473e0
// <lambda_af23bc1602ead984e8c567cc3b3b7043>::operator()   bspackedcombinedgeomdataextra.cpp:1385
namespace f4m_1428473f0 {
struct NiBinaryStream {
  virtual ~NiBinaryStream();
  virtual bool good() const;
  virtual void seek(int);
  virtual size_t tell() const;
  virtual void info(void *);
  virtual size_t readBytes(void *, size_t);
  virtual size_t writeBytes(const void *, size_t);
  template <class T> void writeArray(const T *data, unsigned count) {
    write(data, static_cast<unsigned>(count * sizeof(T)));
  }
  size_t position;
  void write(const void *data, unsigned bytes) {
    position += writeBytes(data, bytes);
  }
};
struct NiStream {
  char streamState[0x3a0];
  NiBinaryStream *output;
};
struct GeometryWriter {
  NiStream *stream;
  template <class T> void write(const T &v) {
    stream->output->write(&v, sizeof(T));
  }
};
struct MeshTransform {
  float matrix[12], position[3], scale;
  void NiTransform_SaveBinary(NiStream *);
};
struct MeshBound {
  float center[3], radius;
  void NiBound_SaveBinary(NiStream *);
};
struct __declspec(align(16)) MeshPart {
  MeshTransform transform;
  MeshBound bound;
  unsigned id;
};
struct MeshParts : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  MeshPart *begin() const {
    return empty() ? 0 : static_cast<MeshPart *>(data);
  }
  MeshPart *end() const {
    return empty() ? 0 : static_cast<MeshPart *>(data) + size;
  }
};
struct MeshLevels {
  MeshParts *parts;
  unsigned triangles[3], offsets[3], vertexCount;
};
struct GeometryData {
  unsigned __int64 desc;
  unsigned stride() const { return unsigned((desc << 2) & 0x3c); }
};
struct MeshView {
  void *buffer;
  char resourceState[24];
  unsigned indexOffset;
  char *vertices;
  const unsigned short *indices;
  const unsigned short *indexData() const {
    return buffer ? reinterpret_cast<const unsigned short *>(vertices +
                                                             indexOffset)
                  : indices;
  }
};
struct GeometryBufferAccess {
  MeshView *BSGraphics_Renderer_GetTriShapeDataAccess(GeometryData *, bool);
  void BSGraphics_Renderer_ReleaseTriShapeDataAccess(MeshView *);
};
extern GeometryBufferAccess BSGraphics_gRenderer;
unsigned lambda_af23bc16_op_call(GeometryWriter *writer, GeometryData *geometry,
                       const MeshLevels *levels) {
  unsigned total = 0;
  writer->write(levels->vertexCount);
  unsigned levelCount = 3;
  writer->write(levelCount);
  for (unsigned i = 0; i < 3; ++i) {
    writer->write(levels->triangles[i]);
    total += levels->triangles[i];
    writer->write(levels->offsets[i]);
  }
  unsigned parts = levels->parts->size;
  writer->write(parts);
  for (MeshPart &part : *levels->parts) {
    writer->write(part.id);
    part.transform.NiTransform_SaveBinary(writer->stream);
    part.bound.NiBound_SaveBinary(writer->stream);
  }
  writer->write(geometry->desc);
  unsigned vertexBytes = geometry->stride() * levels->vertexCount;
  unsigned indexBytes = total * 3 * sizeof(unsigned short);
  MeshView *view = BSGraphics_gRenderer.BSGraphics_Renderer_GetTriShapeDataAccess(geometry, true);
  writer->stream->output->write(view->vertices, vertexBytes);
  writer->stream->output->writeArray(
      view->indexData(),
      static_cast<unsigned>(indexBytes / sizeof(unsigned short)));
  BSGraphics_gRenderer.BSGraphics_Renderer_ReleaseTriShapeDataAccess(view);
  return 1;
}
}   // namespace f4m_1428473f0

// @f4 0x142847640
// <lambda_ca936b5738360cb17933ef7de376444a>::operator()   bspackedcombinedgeomdataextra.cpp:1604
namespace f4m_142847650 {
struct Inner {
    uint8_t unknown000[0xb0];
    void** unknown0b0;
};

struct Object {
    void* unknown000;
    uint8_t* unknown008;
    Inner* unknown010;
    uint32_t* unknown018;
};

struct Request {
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint8_t unknown014[0xc];
    uint32_t unknown020;
};

bool BSStaticTriShapeDB_Builder_AddShape(void* object, void* context, uint32_t value, uint32_t count, void** element);

bool lambda_ca936b57_op_call(Object* object, void* context, const Request* request)
{
    uint32_t total = request->unknown010 + request->unknown00c + request->unknown008;
    *object->unknown008 = BSStaticTriShapeDB_Builder_AddShape(object->unknown000, context, request->unknown020,
        total * 3, &object->unknown010->unknown0b0[*object->unknown018]);
    ++*object->unknown018;
    return *object->unknown008 != 0;
}
}   // namespace f4m_142847650

// @f4 0x1428476b0
// CreateNS_BSPackedCombinedSharedGeomDataExtra::Create   bspackedcombinedgeomdataextra.cpp:1637
namespace f4m_1428476c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPackedCombinedSharedGeomDataExtra_CreateObject();

void CreateNS_BSPackedCombinedSharedGeomDataExtra_Create(void)
{
    BSPackedCombinedSharedGeomDataExtra_CreateObject();
    return;
}
}   // namespace f4m_1428476c0

// @f4 0x1428476e0
// <lambda_77732676595522dbe41a97ff2e1c5df2>::operator()   bspackedcombinedgeomdataextra.cpp:1687
namespace f4m_1428476f0 {
struct OutputStream {
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual uint64_t Write(const void* source, uint64_t size);

    uint64_t bytesWritten;
};

struct SaveContext {
    uint64_t field_00;
    char field_08[0x398];
    OutputStream* stream;

    void Write(const void* source, uint64_t size) {
        OutputStream* output = stream;
        output->bytesWritten += output->Write(source, size);
    }
};

struct Owner {
    uint64_t field_00;
    SaveContext* context;
};

struct ElementTail {
    uint64_t field_00;
    uint64_t field_08;
};

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    ElementTail tail;
    uint32_t value;
    uint32_t field_54;
    uint64_t field_58;
};

struct ElementArray {
    Element* data;
    uint32_t capacity;
    uint32_t field_0c;
    uint32_t size;

    bool empty() { return size == 0; }
    Element* begin() { return empty() ? 0 : data; }
    Element* end() { return empty() ? 0 : data + size; }
};

struct Record {
    ElementArray* elements;
    float first[3];
    float second[3];
    uint32_t field_20;
};

void NiTransform_SaveBinary(Element* element, SaveContext* context);
void NiBound_SaveBinary(ElementTail* tail, SaveContext* context);

// src: reasoned name (the PDB's <lambda_77732676595522dbe41a97ff2e1c5df2>::operator() in BSShader/BSPackedCombinedGeomDataExtra.cpp, which saves one combined-geometry record: level count, bounds axes, elements) 0x1428476f0
int SaveCombinedGeomRecord(Owner* owner, uint64_t* apData, Record* arData) {
    Record* r = arData;
    owner->context->Write(&r->field_20, 4);
    uint32_t uilevels = 3;
    owner->context->Write(&uilevels, 4);
    for (int i = 0; i != 3; ++i) {
        owner->context->Write(&r->first[i], 4);
        owner->context->Write(&r->second[i], 4);
    }
    uint32_t count = r->elements->size;
    owner->context->Write(&count, 4);
    ElementArray* elements = r->elements;
    Element* end = 0;
    Element* begin = end;
    uint64_t size = elements->size;
    if ((uint32_t)size != 0) {
        begin = elements->data;
        end = begin + size;
    }
    for (Element* element = begin; element != end; ++element) {
        owner->context->Write(&element->value, 4);
        NiTransform_SaveBinary(element, owner->context);
        NiBound_SaveBinary(&element->tail, owner->context);
    }
    uint64_t* h = apData;
    owner->context->Write(h, 8);
    return 1;
}
}   // namespace f4m_1428476f0

// @f4 0x142847890
// <lambda_b6ed31fc675d8ed07d8f3bfa90bb69f9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428478a0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b6ed31fc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428478a0

// @f4 0x142847910
// <lambda_2954bf3fc1c5d47ec8cdb0f3a570c7ac>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142847920 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2954bf3f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142847920

// @f4 0x1428479a0
// <lambda_fe896b46365c79613fb6f2a7d6fab71b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428479b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_fe896b46_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1428479b0

// @f4 0x1428479c0
// <lambda_fe896b46365c79613fb6f2a7d6fab71b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428479d0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_fe896b46(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1428479d0

// @f4 0x142847a10
// <lambda_d3d942f2e9acb7073c563715a0236c96>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142847a20 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_d3d942f2_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142847a20

// @f4 0x142847a30
// <lambda_d3d942f2e9acb7073c563715a0236c96>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142847a40 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* apManager, void* apArg);

bool lambda_d3d942f2(void* apArg)
{
	BSResource_EntryDB_Force_2(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142847a40

// @f4 0x142847b70
// <lambda_992ea5f00aaa6c4eeb0101bc7f108112>::operator()   bspackedcombinedgeomdataextra.h:127
namespace f4m_142847b80 {
typedef uint64_t code_t(...);

uint8_t BSStaticTriShapeDB_Builder_AddShape(int64_t a1, int64_t* a2, int a3, int a4, uint64_t a5);

bool lambda_992ea5f0_op_call(int64_t* a1, uint64_t a2, int64_t a3)
{
    int64_t shapeData;
    uint8_t accepted;
    uint64_t* context;
    uint32_t shapeSum;
    uint64_t extra;

    shapeData = *(int64_t *)(*a1 + 0x78) + (0xffffffff & a3) * 0x28;
    context = (uint64_t *)a1[1];
    shapeSum = *(int *)(shapeData + 0x10) + *(int *)(shapeData + 0xcu) + *(int32_t *)(8 + shapeData);
    extra = *(uint64_t *)(*(uint64_t *)((uint8_t*)context + 0x10) + 0xb0) + (int64_t)*(unsigned int *)context[3u] * 8;
    accepted = BSStaticTriShapeDB_Builder_AddShape(*context, (int64_t *)(a2), *(uint32_t *)(shapeData + 0x20), shapeSum * 3, extra);
    *(uint8_t *)context[1] = accepted;
    *(int *)context[3] = *(int32_t *)context[3] + 1;
    return *(char *)context[1] != '\0';
}
}   // namespace f4m_142847b80

// @f4 0x142847c30
// BSScrapArray<bool>::BSScrapArray<bool><bool>   bsscraparray.inl:62
namespace f4m_142847c40 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142847c40

// @f4 0x142847c50
// BSTArray<bool,BSScrapArrayAllocator>::BSTArray<bool,BSScrapArrayAllocator><bool>   bstarray.inl:89
namespace f4m_142847c60 {
struct Object;
struct Localm18;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* DAT_142c49db8[];
void BSTArrayBase_ctor(void*);
unsigned char BSTArrayBase_InitialReserve(void*, void*, unsigned int, unsigned int);
void BSTArray_AddN(Object*, void*, unsigned int);

Object* BSTArray_ctor(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	Localm18 kLocalm18;
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	BSTArrayBase_ctor(&apThis->k18);
	kLocalm18.p8 = apThis;
	kLocalm18.pVtable = DAT_142c49db8;
	unsigned char r1 = BSTArrayBase_InitialReserve(&apThis->k18, &kLocalm18, (unsigned int)auiArg1, 1);
	if ((unsigned char)r1)
	{
	BSTArray_AddN(apThis, &auiArg3, (unsigned int)auiArg2);
	}
	return apThis;
}
}   // namespace f4m_142847c60

// @f4 0x142847ce0
// BSCRC32::CRC<BSStaticTriShapeDB::CpuBuffer *>   bscrc32.h:107
namespace f4m_142847cf0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_142847cf0

// @f4 0x142847d00
// BSCRC32::CRC<BSStaticTriShapeDB::CpuBuffer *>   bscrc32.h:96
namespace f4m_142847d10 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_142847d10

// @f4 0x142847d20
// BSCRC32::CRC<BSGraphics::TriShape *>   bscrc32.h:107
namespace f4m_142847d30 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_142847d30

// @f4 0x142847d40
// BSCRC32::CRC<BSGraphics::TriShape *>   bscrc32.h:96
namespace f4m_142847d50 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_4(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_142847d50

// @f4 0x142847e30
// BSTArray<NiBound,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<NiBound const &>   bstarray.inl:1352
namespace f4m_142847e40 {
class NiPoint3 {
    float x, y, z;
public:
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
class NiBound {
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
public:
    NiBound(const NiBound& rhs) : m_kCenter(rhs.m_kCenter), m_fRadius(rhs.m_fRadius) {
        m_iRadiusAsInt = rhs.m_iRadiusAsInt;
    }
};

template<unsigned Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    protected:
        void* data;
        unsigned capacity;
    };
};
template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

typedef BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> BoundArray;

template<> template<>
// src: PC_PDB_2019 0x142847e40
void BoundArray::ConstructItems<const NiBound&>(unsigned aiStartIndex, unsigned aiCount, const NiBound& aP0) {
    NiBound* next = static_cast<NiBound*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiBound(aP0);
}
}   // namespace f4m_142847e40

// @f4 0x142847fc0
// BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1505
namespace f4m_142847fd0 {
struct HashEntry_142847fd0 {
    uint64_t key;
    uint32_t value;
    uint32_t pad0C;
    HashEntry_142847fd0* next;
};

struct HashIterator_142847fd0 {
    typedef HashEntry_142847fd0 Entry;

    HashIterator_142847fd0(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    HashIterator_142847fd0& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }

    Entry* current;
    Entry* end;
};

struct HashTable_142847fd0 {
    typedef HashEntry_142847fd0 Entry;
    typedef HashIterator_142847fd0 Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

struct Record_142847fd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct RecordOwner_142847fd0 {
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
    Record_142847fd0* records;
};

struct VisitContext_142847fd0 {
    RecordOwner_142847fd0* owner;
    void* target;
};

int lambda_77732676_op_call(void* target, uint64_t key, Record_142847fd0* record);

// Hands every occupied entry's record to the target until it stops returning 1.
void BSTScatterTableBase_ForEachImpl_3(HashTable_142847fd0* table, VisitContext_142847fd0* context)
{
    HashTable_142847fd0::Iterator it = table->begin();
    HashEntry_142847fd0* last = table->end();
    int result = 1;
    for (; it != last && result == 1; ++it) {
        uint64_t key = it.current->key;
        Record_142847fd0* records = context->owner->records;
        result = lambda_77732676_op_call(context->target, key, &records[it.current->value]);
    }
}
}   // namespace f4m_142847fd0

// @f4 0x142848070
// BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTable   bstscattertable.h:1505
namespace f4m_142848080 {
struct Entry_142848080 {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry_142848080* next;
};

struct Iter_142848080 {
    Entry_142848080* cur;
    Entry_142848080* end;

    Iter_142848080(Entry_142848080* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_142848080 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_142848080* entries;

    Iter_142848080 Begin() const {
        return Iter_142848080(entries, cap);
    }

    Entry_142848080* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Elem40_142848080 {
    uint8_t raw[0x28];
};

struct Holder_142848080 {
    uint8_t pad00[0x78];
    Elem40_142848080* arr;
};

struct Visitor_142848080 {
    Holder_142848080* holder;
    void* ctx;
};

extern "C" uint32_t __fastcall lambda_68707ef3_op_call(void* ctx, uint64_t key, Elem40_142848080* elem);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: reasoned name
void Traverse_142848080(Table_142848080* table, Visitor_142848080* vis) {
    Iter_142848080 it = table->Begin();
    Entry_142848080* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        Elem40_142848080* arr = vis->holder->arr;
        uint64_t k = it.cur->key;
        cont = lambda_68707ef3_op_call(vis->ctx, k, arr + it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_142848080

// @f4 0x142848120
// BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTable   bstscattertable.h:1505
namespace f4m_142848130 {
struct Visitor;
uint32_t lambda_53e3c4f4_op_call(Visitor* visitor, void* key, uint32_t value);

// One slot of the map: the key, its value and the chain link, which is null while the slot is free.
struct MapEntry {
    void* key;
    uint32_t value;
    MapEntry* next;
};

// Walks the used slots of a map.
struct MapIterator {
    MapIterator() : entry(0), end(0) {}

    void SkipFree()
    {
        while (IsFree()) {
            ++entry;
        }
    }

    // Whether the iterator stands on a slot that holds nothing.
    bool IsFree() const { return entry < end && !entry->next; }

    MapIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
        return *this;
    }

    MapEntry* entry;
    MapEntry* end;
};

// Scatter table from pointers to numbers.  src: modding community (BSTScatterTable layout)
struct PointerMap {
    void BSTScatterTableBase_ForEachImpl_4(Visitor* visitor);

    MapIterator begin()
    {
        MapIterator it;
        if (entries) {
            it.entry = entries;
            it.end = entries + capacity;
            it.SkipFree();
        }
        return it;
    }

    MapEntry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    MapEntry* sentinel;
    uint64_t unk18;
    MapEntry* entries;
};

// Passes every key and value of the map to the visitor until it answers something other than 1 (go on).
void PointerMap::BSTScatterTableBase_ForEachImpl_4(Visitor* visitor)
{
    MapIterator it = begin();
    MapEntry* last = end();
    uint32_t result = 1;
    for (; it.entry != last && result == 1; ++it) {
        result = lambda_53e3c4f4_op_call(visitor, it.entry->key, it.entry->value);
    }
}
}   // namespace f4m_142848130

// @f4 0x1428481c0
// BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1505
namespace f4m_1428481d0 {
// BSTScatterTableBase_ForEachImpl - name unknown (accepted placeholder, Q9).
// Iterates a sparse table of entries, invoking the callback for each occupied one.

extern "C" int lambda_af23bc16_op_call(void* a, void* b, uint64_t c);

struct Entry {
    uint64_t object;
    uint32_t index;
    uint32_t unk0c;
    uint64_t handle;
};

struct Table {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

struct Context {
    void* provider;
    void* sink;
};

void BSTScatterTableBase_ForEachImpl(Table* table, Context* ctx)
{
    Entry* begin = table->entries;
    Entry* it = nullptr;
    Entry* scanEnd = nullptr;
    if (begin)
    {
        it = begin;
        scanEnd = begin + table->count;
        while (it < scanEnd && (it->handle == 0 ? (++it, true) : false))
        {
        }
    }

    Entry* loopEnd = nullptr;
    if (begin)
        loopEnd = begin + table->count;

    int keepGoing = 1;
    if (it == loopEnd)
        goto finished;

process:
    if (keepGoing != 1)
        goto finished;
    {
        uint64_t object = it->object;
        uint64_t base = *(uint64_t*)((char*)ctx->provider + 0x78);
        keepGoing = lambda_af23bc16_op_call(ctx->sink, (void*)object, base + (uint64_t)it->index * 40);
    }

    do
    {
        ++it;
    } while (it < scanEnd && it->handle == 0);

    if (it != loopEnd)
        goto process;

finished:
    ;
}
}   // namespace f4m_1428481d0

// @f4 0x142848390
// BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTable   bstscattertable.h:1505
namespace f4m_1428483a0 {
struct Entry_1428483a0 {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry_1428483a0* next;
};

struct Iter_1428483a0 {
    Entry_1428483a0* cur;
    Entry_1428483a0* end;

    Iter_1428483a0(Entry_1428483a0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_1428483a0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_1428483a0* entries;

    Iter_1428483a0 Begin() const {
        return Iter_1428483a0(entries, cap);
    }

    Entry_1428483a0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Elem40_1428483a0 {
    uint8_t raw[0x28];
};

struct Holder_1428483a0 {
    uint8_t pad00[0x78];
    Elem40_1428483a0* arr;
};

struct Visitor_1428483a0 {
    Holder_1428483a0* holder;
    void* ctx;
};

extern "C" uint32_t __fastcall lambda_5b59a855_op_call(void* ctx, uint64_t key, Elem40_1428483a0* elem);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: reasoned name
void Traverse_1428483a0(Table_1428483a0* table, Visitor_1428483a0* vis) {
    Iter_1428483a0 it = table->Begin();
    Entry_1428483a0* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        Elem40_1428483a0* arr = vis->holder->arr;
        uint64_t k = it.cur->key;
        cont = lambda_5b59a855_op_call(vis->ctx, k, arr + it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1428483a0

// @f4 0x142848440
// BSPackedCombinedGeomDataExtra::ForEachShape<<lambda_5b59a85519ed233dc8b2c44f554ac6fe> >   bspackedcombinedgeomdataextra.h:116
namespace f4m_142848450 {
struct Pair_142848450 {
    void* object;
    void* argument;
};
struct Object_142848450 {
    char pad00[0x20];
    char member[1];  // 20
};
void* BSTScatterTableBase_ForEachImpl_5(void* member, Pair_142848450* pair);

// Calls BSTScatterTableBase_ForEachImpl_5 on the member at +0x20 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachShape(Object_142848450* object, void* argument)
{
    Pair_142848450 pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl_5(object->member, &pair);
}
}   // namespace f4m_142848450

// @f4 0x142848470
// BSPackedCombinedGeomDataExtra::ForEachShape<<lambda_68707ef3a63e0fe12189b6cce3aa0a0d> >   bspackedcombinedgeomdataextra.h:116
namespace f4m_142848480 {
struct Pair_142848480 {
    void* object;
    void* argument;
};
struct Object_142848480 {
    char pad00[0x20];
    char member[1];  // 20
};
void* BSTScatterTableBase_ForEachImpl_6(void* member, Pair_142848480* pair);

// Calls BSTScatterTableBase_ForEachImpl_6 on the member at +0x20 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachShape_2(Object_142848480* object, void* argument)
{
    Pair_142848480 pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl_6(object->member, &pair);
}
}   // namespace f4m_142848480

// @f4 0x1428484a0
// BSPackedCombinedGeomDataExtra::ForEachSrcShape<<lambda_77732676595522dbe41a97ff2e1c5df2> >   bspackedcombinedgeomdataextra.h:121
namespace f4m_1428484b0 {
struct Pair_1428484b0 {
    void* object;
    void* argument;
};
struct Object_1428484b0 {
    char pad00[0x50];
    char member[1];  // 50
};
void* BSTScatterTableBase_ForEachImpl_3(void* member, Pair_1428484b0* pair);

// Calls BSTScatterTableBase_ForEachImpl_3 on the member at +0x50 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachSrcShape(Object_1428484b0* object, void* argument)
{
    Pair_1428484b0 pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl_3(object->member, &pair);
}
}   // namespace f4m_1428484b0

// @f4 0x1428484d0
// BSPackedCombinedGeomDataExtra::ForEachSrcShape<<lambda_af23bc1602ead984e8c567cc3b3b7043> >   bspackedcombinedgeomdataextra.h:121
namespace f4m_1428484e0 {
struct Pair_1428484e0 {
    void* object;
    void* argument;
};
struct Object_1428484e0 {
    char pad00[0x50];
    char member[1];  // 50
};
void* BSTScatterTableBase_ForEachImpl(void* member, Pair_1428484e0* pair);

// Calls BSTScatterTableBase_ForEachImpl on the member at +0x50 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachSrcShape_2(Object_1428484e0* object, void* argument)
{
    Pair_1428484e0 pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl(object->member, &pair);
}
}   // namespace f4m_1428484e0

// @f4 0x142848500
// BSPackedCombinedGeomDataExtra::ForEachSrcShape<<lambda_ca936b5738360cb17933ef7de376444a> >   bspackedcombinedgeomdataextra.h:121
namespace f4m_142848510 {
struct Pair_1428484b0 {
    void* object;
    void* argument;
};
struct Object_1428484b0 {
    char pad00[0x50];
    char member[1];  // 50
};
void* BSTScatterTableBase_ForEachImpl_2(void* member, Pair_1428484b0* pair);

// Calls BSTScatterTableBase_ForEachImpl_2 on the member at +0x50 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachSrcShape_3(Object_1428484b0* object, void* argument)
{
    Pair_1428484b0 pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl_2(object->member, &pair);
}
}   // namespace f4m_142848510

// @f4 0x142848530
// BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:342
namespace f4m_142848540 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_142848540

// @f4 0x1428485a0
// BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTable   bstscattertable.h:962
namespace f4m_1428485b0 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_1428485b0
{
    void* key;                      // 0x00
    uint32_t value;                 // 0x08
    uint32_t unk0c;
    MapEntry_1428485b0* next;       // 0x10
};

// src: reasoned name
struct HashMap_1428485b0
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_1428485b0* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner_1428485b0;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void lambda_39f59bf9_op_call(EntryOwner_1428485b0* owner, void* key, uint32_t value);
void MemoryManager_UpdateInitState(uint64_t* global, int* flag);
struct OwnedObject;
void MemoryManager_Deallocate(uint64_t* global, OwnedObject* block, int mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable(HashMap_1428485b0* map, EntryOwner_1428485b0* owner, bool freeBuckets)
{
    MapEntry_1428485b0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    lambda_39f59bf9_op_call(owner, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1428485b0

// @f4 0x142848660
// BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:962
namespace f4m_142848670 {
// src: reasoned name unknown; kept as the placeholder (BSTScatterTableBase<...TriShape*, unsigned int...>::KillTable).
// Empties a TriShape -> id table, releasing each key through the renderer when the owner asks for it, and frees
// the storage when requested.

namespace BSGraphics
{
    class TriShape;
}

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend struct Table142848670;
};

extern MemoryManager DAT_1438cc980;   // the engine memory manager
extern unsigned int DAT_1438cce00;    // its initialisation state

class Renderer142848670
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void ReleaseTriShape(BSGraphics::TriShape* apShape);
};

extern Renderer142848670* IRendererResourceManager_pInstance;

struct Owner142848670
{
    uint8_t unk00[0xa8];
    bool bReleaseShapes;
};

// The KillTable functor (a lambda capturing its owner).
struct Killer142848670
{
    void operator()(BSGraphics::TriShape* apKey, unsigned int) const
    {
        if (pOwner->bReleaseShapes)
            IRendererResourceManager_pInstance->ReleaseTriShape(apKey);
    }

    Owner142848670* pOwner;
};

struct Entry142848670
{
    BSGraphics::TriShape* key;
    unsigned int value;
    Entry142848670* pNext;
};

struct Table142848670
{
    static void Free(void* apMemory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(apMemory, false);
    }

    void BSTScatterTableBase_KillTable_2(Killer142848670& aFunctor, bool abFreeMemory);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* unk10;
    Entry142848670* pSentinel;
    Entry142848670* pTable;
};

void Table142848670::BSTScatterTableBase_KillTable_2(Killer142848670& aFunctor, bool abFreeMemory)
{
    Entry142848670* entry = pTable;
    if (entry)
    {
        uint32_t remaining = uiSize;
        while (remaining)
        {
            --remaining;
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            Free(pTable);
            uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace f4m_142848670

// @f4 0x142848730
// BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTab   bstscattertable.h:438
namespace f4m_142848740 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_142848740

// @f4 0x1428488a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:438
namespace f4m_1428488b0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1428488b0

// @f4 0x142848a10
// BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTable   bstscattertable.h:1058
namespace f4m_142848a20 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_142848a20

// @f4 0x142848aa0
// BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1058
namespace f4m_142848ab0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_142848ab0

// @f4 0x142848b40
// BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:56
namespace f4m_142848b50 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const DAT_142c6b140[];
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayFor60ByteEntries(uint8_t* fields, uint32_t count) {
    BSTAlignedHeapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c6b140, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x60);
    return fields;
}
}   // namespace f4m_142848b50

// @f4 0x142848ba0
// BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_142848bb0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_2(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_142848bb0

// @f4 0x142848d30
// BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_142848d40 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_142848d40

// @f4 0x142848f30
// BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>::`scalar deleting destructor'
namespace f4m_142848f40 {
// The block of a BSTArray whose allocator is not identified yet (its free and destructor are 0x141b11720 / 0x141b11790).
struct PooledArrayAllocator142848f40 {
    void* data;
    uint32_t capacity;
};

// A heap-allocated BSTArray owned through the global pool (twin of 0x140831990 with another allocator type).
struct PooledArray142848f40 {
    PooledArrayAllocator142848f40 allocator;
    BSTArrayBase count;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(PooledArrayAllocator142848f40* allocator);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTAlignedHeapArrayAllocatorBase_dtor(PooledArrayAllocator142848f40* allocator);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: reasoned name (scalar deleting destructor of a pooled array)
PooledArray142848f40* DestroyPooledArray_142848f40(PooledArray142848f40* array, uint32_t flags)
{
    if (array->allocator.data) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(&array->allocator);
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTAlignedHeapArrayAllocatorBase_dtor(&array->allocator);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, array, 0);
    }
    return array;
}
}   // namespace f4m_142848f40

// @f4 0x142848fb0
// BSPackedCombinedSharedGeomDataExtra::`scalar deleting destructor'
namespace f4m_142848fc0 {
extern const unsigned char DAT_143097de8[];  // BSPackedCombinedSharedGeomDataExtra vftable  // src: RTTI
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned DAT_1438cce00;               // MemoryManager initFence

// BSPackedCombinedSharedGeomDataExtra  // src: PDB 1.10.155
struct BSPackedCombinedSharedGeomDataExtra
{
    const unsigned char* vftable;  // +0
    char pad[0xb0 - 8];
    void* pGeomDataIDA;            // +0xb0
};

extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155
extern void BSPackedCombinedGeomDataExtra_dtor(void* self);                           // ~BSPackedCombinedGeomDataExtra  // src: PDB 1.10.155

// BSPackedCombinedSharedGeomDataExtra::`scalar deleting destructor'  // src: PDB 1.10.155
BSPackedCombinedSharedGeomDataExtra* BSPackedCombinedSharedGeomDataExtra_scalar_deleting_destructor(BSPackedCombinedSharedGeomDataExtra* self, int flags)
{
    void* pGeomDataIDA = self->pGeomDataIDA;
    self->vftable = DAT_143097de8;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, pGeomDataIDA, false);
    BSPackedCombinedGeomDataExtra_dtor(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142848fc0

// @f4 0x142849060
// BSPackedSharedGeometryBuilder::`scalar deleting destructor'
namespace f4m_142849070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPackedSharedGeometryBuilder_dtor(void*, int);

void* BSPackedSharedGeometryBuilder_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPackedSharedGeometryBuilder_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142849070

// @f4 0x1428490c0
// BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:584
namespace f4m_1428490d0 {
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(m_pEntry[0], _mm_load_ps(other.m_pEntry[0]));
        _mm_store_ps(m_pEntry[1], _mm_load_ps(other.m_pEntry[1]));
        _mm_store_ps(m_pEntry[2], _mm_load_ps(other.m_pEntry[2]));
    }
};

class __declspec(align(16)) NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
    NiTransform(const NiTransform& other)
        : m_Rotate(other.m_Rotate), m_fScale(1.0f)
    {
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&other.m_Translate.x));
    }
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
    NiBound(const NiBound& other)
        : m_kCenter(other.m_kCenter), m_fRadius(other.m_fRadius) { m_iRadiusAsInt = other.m_iRadiusAsInt; }
};

class BSPackedCombinedGeomDataExtra {
public:
    struct __declspec(align(16)) GeomData {
        NiTransform Transform;
        NiBound BoundingObject;
        float LookupScale;
        GeomData(const GeomData& other)
            : Transform(other.Transform), BoundingObject(other.BoundingObject), LookupScale(other.LookupScale) {}
    };
};

class BSTAlignedHeapArrayAllocatorBase {
public:
    void* pBuffer;
    unsigned int iAllocSize;
};

template<unsigned int Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    public:
        Allocator* allocator;
        AllocatorFunctor(Allocator* value) : allocator(value) {}
        bool Allocate(unsigned int, unsigned int);
        bool Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
        void Deallocate();
    };
};

template<unsigned int Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase {};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    unsigned int Add(const T& aValue);
};

extern const void* const DAT_142c6b140;
unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, unsigned int count, unsigned int elemSize);

// src: PC_PDB_2019 0x1428490d0
template<>
unsigned int BSTArray<BSPackedCombinedGeomDataExtra::GeomData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(const BSPackedCombinedGeomDataExtra::GeomData& aValue)
{
    unsigned int uiCapacity = iAllocSize;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(static_cast<BSTAlignedHeapArrayAllocator<16>::Allocator*>(this));
    unsigned int index = AddUninitialized(functor, uiCapacity, sizeof(BSPackedCombinedGeomDataExtra::GeomData));
    if (index != (unsigned int)-1) {
        new (static_cast<BSPackedCombinedGeomDataExtra::GeomData*>(pBuffer) + index) BSPackedCombinedGeomDataExtra::GeomData(aValue);
    }
    return index;
}
}   // namespace f4m_1428490d0

// @f4 0x142849170
// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_142849180 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add_2();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_Add_2()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 40);
}
}   // namespace f4m_142849180

// @f4 0x1428491b0
// BSTArray<NiBound,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:584
namespace f4m_1428491c0 {
extern void* DAT_142c6b140;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor_1428491c0 {
    void* vftable;
    void* allocator;
};

struct Elem_1428491c0 {
    uint32_t m_o0;
    uint32_t m_o4;
    uint32_t m_o8;
    uint32_t m_oc;
};

struct Array_1428491c0 {
    Elem_1428491c0* m_o0;
    uint32_t m_o8;
    uint32_t m_pad;
    uint8_t m_o10;
};

uint32_t BSTArray_Add(Array_1428491c0* pThis, Elem_1428491c0* pVal) {
    Functor_1428491c0 functor;
    functor.vftable = &DAT_142c6b140;
    functor.allocator = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o8, 16);
    if (idx != 0xFFFFFFFF) {
        Elem_1428491c0* pElem = pThis->m_o0 + idx;
        if (pElem) {
            pElem->m_o0 = pVal->m_o0;
            pElem->m_o4 = pVal->m_o4;
            pElem->m_o8 = pVal->m_o8;
            pElem->m_oc = pVal->m_oc;
            pElem->m_oc = pVal->m_oc;
        }
    }
    return idx;
}
}   // namespace f4m_1428491c0

// @f4 0x142849240
// BSTArray<bool,BSScrapArrayAllocator>::AddN   bstarray.inl:714
namespace f4m_142849250 {
class BSScrapArrayAllocator
{
public:
    void* heap;         // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t AddN(const T& aValue, uint32_t aiHowMany);
};

// src: PC_PDB_2019 0x142849250
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::AddN(const T& aValue, uint32_t aiHowMany)
{
    uint32_t index = size;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    if (!BSTArrayBase_SetAllocSize(this, functor, this->capacity, index + aiHowMany, 1))
        return 0xffffffff;
    T* item = (T*)this->data + size;
    for (uint32_t i = 0; i < aiHowMany; ++i, ++item)
    {
        if (item)
            *item = aValue;
    }
    size += aiHowMany;
    return index;
}

template uint32_t BSTArray<bool, BSScrapArrayAllocator>::AddN(const bool&, uint32_t);
}   // namespace f4m_142849250

// @f4 0x1428492f0
// BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142849300 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize60(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x60);
}
}   // namespace f4m_142849300

// @f4 0x142849330
// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142849340 {
struct BSPackedCombinedGeomDataExtra_ShapeData;  // BSPackedCombinedGeomDataExtra::ShapeData

// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>
struct BSPackedCombinedGeomDataExtra_ShapeDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPackedCombinedGeomDataExtra_ShapeDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSPackedCombinedGeomDataExtra::ShapeData) */);
}
}   // namespace f4m_142849340

// @f4 0x142849370
// BSTArray<NiBound,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142849380 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_142849380

// @f4 0x1428493b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1428493c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1428493c0

// @f4 0x142849400
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_142849410 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142849410

// @f4 0x142849450
// BSTObjectArena<BSStaticTriShapeDB::Builder::DataListElem *,BSTObjectArenaHeapAlloc,1024>::Begin   bstobjectarena.h:554
namespace f4m_142849460 {
struct Page
{
    unsigned char data[0x2000];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x2000 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_Begin(Position* result) const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_Begin(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_142849460

// @f4 0x142849540
// BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_142849550 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_142849550

// @f4 0x142849690
// BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:301
namespace f4m_1428496a0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1428496a0

// @f4 0x1428496f0
// BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1133
namespace f4m_142849700 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_142849700

// @f4 0x142849790
// BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTab   bstscattertable.h:236
namespace f4m_1428497a0 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        --table->freeCount;
    }
    return freeEntry;
}
}   // namespace f4m_1428497a0

// @f4 0x1428497f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:236
namespace f4m_142849800 {
// BSTScatterTableEntry<BSGraphics::TriShape*, uint>: one slot of the hash table.
struct BSGraphics_TriShapeUintEntry {
    void* key;
    uint32_t value;
    BSGraphics_TriShapeUintEntry* next;
};

// BSTScatterTableKernel for keys BSGraphics::TriShape* and values uint: the counts of a hash table.
struct BSGraphics_TriShapeUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSGraphics_TriShapeUintEntry* GetNewEntry(BSGraphics_TriShapeUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSGraphics_TriShapeUintEntry* BSGraphics_TriShapeUintEntryKernel::GetNewEntry(BSGraphics_TriShapeUintEntry* entries)
{
    BSGraphics_TriShapeUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_142849800

// @f4 0x142849890
// BSPackedCombinedSharedGeomDataExtra::GetRTTI   bspackedcombinedgeomdataextra.h:197
namespace f4m_1428498a0 {
class NiRTTI;
class BSPackedCombinedSharedGeomDataExtra;
extern const NiRTTI BSPackedCombinedSharedGeomDataExtra_ms_RTTI;

// src: RTTI identifies the receiver of BSPackedCombinedSharedGeomDataExtra_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSPackedCombinedSharedGeomDataExtra_GetRTTI(const BSPackedCombinedSharedGeomDataExtra*)
{
    return &BSPackedCombinedSharedGeomDataExtra_ms_RTTI;
}
}   // namespace f4m_1428498a0

// @f4 0x1428498a0
// BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>::Hash   bstscattertable.h:1634
namespace f4m_1428498b0 {
struct BSStaticTriShapeDB_CpuBuffer; // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSTScatterTableDefaultHashPolicy // empty policy type
{
	unsigned int Hash(BSStaticTriShapeDB_CpuBuffer* const* aKey) const;
};

unsigned int __fastcall BSCRC32_GenerateCRC(unsigned int* crcOut, unsigned __int64 data, unsigned int flag); // BSCRC32::GenerateCRC

unsigned int BSTScatterTableDefaultHashPolicy::Hash(BSStaticTriShapeDB_CpuBuffer* const* aKey) const
{
	unsigned int aiCRC;
	BSCRC32_GenerateCRC(&aiCRC, (unsigned __int64)*aKey, 0);
	return aiCRC;
}
}   // namespace f4m_1428498b0

// @f4 0x1428498c0
// BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>::Hash   bstscattertable.h:1634
namespace f4m_1428498d0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1428498d0

// @f4 0x142849960
// BSTArray<BSPackedCombinedGeomDataExtra::GeomData,BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialReserve   bstarray.inl:1486
namespace f4m_142849970 {
extern const void* const DAT_142c6b140[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedArrayFor60ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c6b140, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0x60);
}
}   // namespace f4m_142849970

// @f4 0x142849a00
// BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTable   bstscattertable.h:916
namespace f4m_142849a10 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_3(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142849a10

// @f4 0x142849b10
// BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:916
namespace f4m_142849b20 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142849b20

// @f4 0x142849c30
// BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTable   bstscattertable.h:1030
namespace f4m_142849c40 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_142849c40

// @f4 0x142849d20
// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142849d30 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_142849d30

// @f4 0x142849d60
// BSTArray<NiBound,BSTAlignedHeapArrayAllocator<16>::Allocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142849d70 {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c6b140[];

uint64_t BSTArray_SetAllocSize_2(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c6b140);
    const uint64_t callResult1 = BSTArrayBase_SetAllocSize((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value1, static_cast<uint32_t>(arg2), 16);
    return callResult1;
}
}   // namespace f4m_142849d70

// @f4 0x142849da0
// BSTArray<bool,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142849db0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 1);
}
}   // namespace f4m_142849db0

// @f4 0x142849e00
// BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTab   bstscattertable.h:370
namespace f4m_142849e10 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142849e10

// @f4 0x142849f50
// BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:370
namespace f4m_142849f60 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142849f60

// @f4 0x14284a0a0
// BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTable   bstscattertable.h:1077
namespace f4m_14284a0b0 {
struct HashMap_14284a0b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14284a0b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14284a0b0* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_14284a0b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14284a0b0

// @f4 0x14284a130
// BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1077
namespace f4m_14284a140 {
struct HashMap_14284a140
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14284a140* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_14284a140* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_14284a140* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_14284a140

// @f4 0x14284a1c0
// BSFadeNode::SetMergedGeomBoundArrayAllocSize   bsfadenode.h:335
namespace f4m_14284a1d0 {
// Heap block of a BSTArray with aligned storage.  src: RTTI (class key)
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    // Lets BSTArrayBase grow or free the block.  src: RTTI (vtable)
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                        uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;
    uint32_t capacity;  // 0x08
};

// BSTArray of 16-byte aligned elements.
// The element count with the shared resize code.
struct ResizableArrayBase : BSTArrayBase
{
    void BSTArrayBase_SetAllocSize(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);
};

struct AlignedArray : BSTAlignedHeapArrayAllocator<16>, ResizableArrayBase
{
    void SetSize(uint32_t newSize)
    {
        AllocatorFunctor allocator(this);
        BSTArrayBase_SetAllocSize(allocator, capacity, newSize, 0x10);
    }
};

// Owner of a 16-byte element array at 0x180.
struct AlignedArrayOwner
{
    uint8_t pad000[0x180];
    AlignedArray items;  // 0x180

    void BSFadeNode_SetMergedGeomBoundArrayAllocSize(uint32_t newSize);
};

// Resizes the element array.
void AlignedArrayOwner::BSFadeNode_SetMergedGeomBoundArrayAllocSize(uint32_t newSize)
{
    items.SetSize(newSize);
}
}   // namespace f4m_14284a1d0

// @f4 0x14284a2d0
// BSTObjectArena<BSStaticTriShapeDB::Builder::DataListElem *,BSTObjectArenaHeapAlloc,1024>::begin   bstobjectarena.h:555
namespace f4m_14284a2e0 {
struct Page
{
    unsigned char data[0x2000];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x2000 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_begin(Position* result) const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_begin(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_14284a2e0

// @f4 0x142b4bf40
// `dynamic initializer for 'BSPackedCombinedGeomDataExtra::TagS''   bspackedcombinedgeomdataextra.cpp:37
namespace f4m_142b4bf50 {
class BSFixedString;

extern BSFixedString BSPackedCombinedGeomDataExtra_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializePCDFixedString()
{
    BSFixedString_ctor(&BSPackedCombinedGeomDataExtra_TagS, "PCD");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142b4bf50

// @f4 0x142b4bf70
// `dynamic initializer for 'BSPackedCombinedGeomDataExtra::ms_RTTI''   bspackedcombinedgeomdataextra.cpp:34
namespace f4m_142b4bf80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPackedCombinedGeomDataExtra_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPackedCombinedGeomDataExtra type by name.  src: STRING "BSPackedCombinedGeomDataExtra"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPackedCombinedGeomDataExtra_ms_RTTI, "BSPackedCombinedGeomDataExtra", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142b4bf80

// @f4 0x142b4bf90
// `dynamic initializer for 'BSPackedCombinedSharedGeomDataExtra::ms_RTTI''   bspackedcombinedgeomdataextra.cpp:1635
namespace f4m_142b4bfa0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPackedCombinedSharedGeomDataExtra_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPackedCombinedSharedGeomDataExtra type by name.  src: STRING "BSPackedCombinedSharedGeomDataExtra"
void init_ms_RTTI_2()
{
    NiRTTI_ctor(&BSPackedCombinedSharedGeomDataExtra_ms_RTTI, "BSPackedCombinedSharedGeomDataExtra", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142b4bfa0

// @f4 0x142c09550
// `dynamic atexit destructor for 'BSPackedCombinedGeomDataExtra::TagS''
namespace f4m_142c09560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPackedCombinedGeomDataExtra_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSPackedCombinedGeomDataExtra_TagS); }
}   // namespace f4m_142c09560
