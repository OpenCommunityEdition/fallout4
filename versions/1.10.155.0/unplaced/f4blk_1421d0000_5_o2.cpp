#include "f4_common.h"


// 1.10.163: 0x1421d5f44
namespace f4m_1421d5f44 {
namespace Scaleform {
namespace Render {

struct MeshProvider_KeySupportPrimaryBase_1421d5f44 {
    virtual ~MeshProvider_KeySupportPrimaryBase_1421d5f44();
    char pad[0x8];
};

struct MeshProvider_KeySupportSecondaryBase_1421d5f44 {
    virtual ~MeshProvider_KeySupportSecondaryBase_1421d5f44();
};

class MeshProvider_KeySupport : public MeshProvider_KeySupportPrimaryBase_1421d5f44, public MeshProvider_KeySupportSecondaryBase_1421d5f44 {
public:
    // src: RTTI 0x1421d5f44
    virtual ~MeshProvider_KeySupport();
};

} // namespace Render
} // namespace Scaleform

template <class T>
void InstantiateVtable_1421d5f44() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1421d5f44<Scaleform::Render::MeshProvider_KeySupport>();
}   // namespace f4m_1421d5f44

// 1.10.163: 0x1421d5f50
namespace f4m_1421d5f50 {
namespace Scaleform
{
    // src: reasoned from the reference count and the MeshProvider_KeySupport base symbols.
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();
        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImpl
    {
    };

    namespace Render
    {
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        // src: PC_PDB_2019 0x1421d5f50
        // Destruction through MeshProvider adjusts to the complete object.
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual ~MeshProvider_RCImpl();
        };

        // src: reasoned from the construction of a reference-counted provider.
        template <class T>
        inline T* CreateProvider()
        {
            return new T;
        }

        template MeshProvider_RCImpl* CreateProvider<MeshProvider_RCImpl>();
    }
}
}   // namespace f4m_1421d5f50

// 1.10.163: 0x1421d5f5c
namespace f4m_1421d5f5c {
struct ThunkPrimaryBase_1421d5f5c {
    virtual ~ThunkPrimaryBase_1421d5f5c();
    virtual void FUN_1421d6230();
    char pad[0x8];
};

struct ThunkSecondaryBase_1421d5f5c {
    virtual void FUN_1421d6230();
};

class ThunkOwner_1421d5f5c : public ThunkPrimaryBase_1421d5f5c, public ThunkSecondaryBase_1421d5f5c {
public:
    // src: REASONED 0x1421d5f5c
    virtual void FUN_1421d6230();
};

template <class T>
void InstantiateVtable_1421d5f5c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1421d5f5c<ThunkOwner_1421d5f5c>();
}   // namespace f4m_1421d5f5c
