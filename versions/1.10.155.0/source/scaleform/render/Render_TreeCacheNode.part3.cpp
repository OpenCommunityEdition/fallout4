#include "f4_common.h"


// @f4 0x14235f680
// Scaleform::Render::TreeCacheContainer::~TreeCacheContainer   render_treecachenode.cpp:948
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14235f690 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::TreeCacheContainer vftable (unnamed in the symbol map)
extern const void* const DAT_142ec9570[];

namespace Scaleform
{
    template <class T>
    struct ListNode
    {
        union
        {
            T* pPrev;
            void* pVoidPrev;
        };
        union
        {
            T* pNext;
            void* pVoidNext;
        };
    };

    template <class T, class B = T>
    class List
    {
    public:
        typedef T ValueType;

        ValueType* GetFirst() const { return (ValueType*)Root.pNext; }
        bool IsNull(const ValueType* p) const { return p == (const ValueType*)&Root; }

        ListNode<B> Root;
    };

    namespace Render
    {
        class TreeCacheRoot;
        class TreeCacheContainer;

        class TreeCacheNode : public ListNode<TreeCacheNode>
        {
        public:
            virtual ~TreeCacheNode();
            virtual void vf08();
            virtual void vf10();
            virtual void HandleRemoveNode();

            TreeCacheRoot* pRoot;
            void* unk20;
            void* unk28;
            TreeCacheContainer* pParent;
            void* unk38;
            void* unk40;
            void* unk48;
            void* unk50;
            void* unk58;
            void* unk60;
            void* unk68;
        };

        struct BundleEntryRange
        {
            void* pFirst;
            void* pLast;
            int Length;
        };

        class SF_NOVTABLE TreeCacheContainer : public TreeCacheNode
        {
        public:
            virtual ~TreeCacheContainer();

            List<TreeCacheNode> Children;
            BundleEntryRange CachedChildPattern;
        };

        // src: PC_PDB_2019 0x14235f690
        TreeCacheContainer::~TreeCacheContainer()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ec9570;
            TreeCacheNode* p = Children.GetFirst();
            while (!Children.IsNull(p))
            {
                TreeCacheNode* next = p->pNext;
                p->pParent = 0;
                p->pPrev = 0;
                p->pNext = 0;
                if (p->pRoot)
                    p->HandleRemoveNode();
                p = next;
            }
        }
    }
}
}   // namespace f4m_14235f690
#pragma pop_macro("SF_NOVTABLE")
