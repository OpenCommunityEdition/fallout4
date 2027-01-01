#pragma once
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hclClothSetupExecution;
class hclSetupMeshSection;
class hkMatrix4f;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hclDeformerSetupInput {
public:
    struct Influence {
        static bool moreWeight(const Influence &, const Influence &);
        unsigned short m_transformIndex;
        float m_weight;
    };
    virtual ~hclDeformerSetupInput() {}
    virtual void getVertexTransformInfluences(unsigned short, hkArray<Influence, hkContainerHeapAllocator> &) const = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclDeformerSetupInput);
    hclDeformerSetupInput(hclClothSetupExecution &);
    const hclSetupMeshSection *m_meshSection;
    const hkMatrix4f *m_transformFromSkins;
    hclVertexSelectionInput m_vertexSelection;
    hclClothSetupExecution &m_executionData;
};
