#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>


// 1.10.163: 0x142433214
namespace f4m_142433214 {
namespace Scaleform {
namespace Render {

struct GlyphCachePrimaryBase_142433214 {
    virtual ~GlyphCachePrimaryBase_142433214();
    char pad[0x8];
};

struct GlyphCacheSecondaryBase_142433214 {
    virtual ~GlyphCacheSecondaryBase_142433214();
};

class GlyphCache : public GlyphCachePrimaryBase_142433214, public GlyphCacheSecondaryBase_142433214 {
public:
    // src: RTTI 0x142433214
    virtual ~GlyphCache();
};

} // namespace Render
} // namespace Scaleform

template <class T>
void InstantiateVtable_142433214() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142433214<Scaleform::Render::GlyphCache>();
}   // namespace f4m_142433214

// 1.10.163: 0x142433220
namespace f4m_142433220 {
namespace Scaleform {
namespace Render {

struct GlyphCachePrimaryBase_142433220 {
    virtual ~GlyphCachePrimaryBase_142433220();
    char pad[0x10];
};

struct GlyphCacheSecondaryBase_142433220 {
    virtual ~GlyphCacheSecondaryBase_142433220();
};

class GlyphCache : public GlyphCachePrimaryBase_142433220, public GlyphCacheSecondaryBase_142433220 {
public:
    // src: RTTI 0x142433220
    virtual ~GlyphCache();
};

} // namespace Render
} // namespace Scaleform

template <class T>
void InstantiateVtable_142433220() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142433220<Scaleform::Render::GlyphCache>();
}   // namespace f4m_142433220

// 1.10.163: 0x14243322c
namespace f4m_14243322c {
namespace Scaleform {
    // src: reasoned from the reference-counted primary base and its size
    template <class T, int Stat>
    class RefCountBase
    {
    public:
        virtual ~RefCountBase();
        int RefCount;
    };

    namespace Render {
        // src: PC_PDB_2019 0x142f1af90
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            MeshProvider_RCImpl();
            MeshProvider_RCImpl(const MeshProvider_RCImpl&);
            virtual ~MeshProvider_RCImpl();
        };

        // src: PC_PDB_2019 0x142433650
        // src: PC_PDB_2019 0x14243322c
        // Destruction through MeshProvider adjusts to the complete glyph shape.
        struct VectorGlyphShape : MeshProvider_RCImpl
        {
            template <class Provider>
            explicit VectorGlyphShape(const Provider& provider) : MeshProvider_RCImpl(provider) {}
            virtual ~VectorGlyphShape();
        };

        template VectorGlyphShape::VectorGlyphShape(const MeshProvider_RCImpl&);
    }
}
}   // namespace f4m_14243322c
