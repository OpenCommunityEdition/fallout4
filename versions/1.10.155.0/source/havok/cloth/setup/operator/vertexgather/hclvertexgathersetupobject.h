#pragma once
#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/buffer/simcloth/hclsimclothbuffersetupobject.h"
#include "havok/cloth/setup/operator/hcloperatorsetupobject.h"
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"

class hclClothSetupExecution;
class hclOperator;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hclVertexGatherSetupObject : public hclOperatorSetupObject {
public:
    enum Direction {
        SIMULATION_TO_DISPLAY,
        DISPLAY_TO_SIMULATION,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclVertexGatherSetupObject);
    static const hkClass &staticClass();
    hclVertexGatherSetupObject(hkFinishLoadedObjectFlag flag) :
        hclOperatorSetupObject(flag),
        m_name(flag),
        m_simulationBuffer(flag),
        m_simulationParticleSelection(flag),
        m_displayBuffer(flag),
        m_displayVertexSelection(flag) {
    }
    hclVertexGatherSetupObject();
    virtual ~hclVertexGatherSetupObject();
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual hkResult _createOperators(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
protected:
    hkResult _createVertexGatherOperatorSimulationToDisplay(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
    hkResult _createVertexGatherOperatorDisplayToSimulation(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
    hclOperator *_createVertexGatherOperator(hclClothSetupExecution &, const hkArray<int, hkContainerHeapAllocator> &, unsigned int, unsigned int) const;
    hkResult _getBufferIndices(const hclOperator *, hclClothSetupExecution &, unsigned int, unsigned int, unsigned int &, unsigned int &) const;
public:
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkEnum<Direction, unsigned int> m_direction;
    hkRefPtr<const hclSimClothBufferSetupObject> m_simulationBuffer;
    hclVertexSelectionInput m_simulationParticleSelection;
    hkRefPtr<const hclBufferSetupObject> m_displayBuffer;
    hclVertexSelectionInput m_displayVertexSelection;
    float m_gatherAllThreshold;
    hkBool m_gatherNormals;
};
