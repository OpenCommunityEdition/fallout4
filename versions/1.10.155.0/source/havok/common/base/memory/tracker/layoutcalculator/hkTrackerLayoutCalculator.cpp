#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermultimap/hkpointermultimap.h"
#include "havok/common/base/container/set/hkset.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerarraylayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerenumlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerflagslayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerjobqueuelayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerpadspulayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerpointermaplayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerqueuelayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerrefptrlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackersetlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerstringmaplayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerstringptrlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreecache.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/queue/hkqueue.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class Dummy;

hkTrackerLayoutCalculator::hkTrackerLayoutCalculator(hkTrackerTypeTreeCache *typeCache) : m_typeCache(typeCache) {
    hkTrackerArrayLayoutHandler *handler = new hkTrackerArrayLayoutHandler;
    addHandler("hkArrayBase", handler);
    addHandler("hkArray", handler);
    addHandler("hkInplaceArray", handler);
    addHandler("hkSmallArray", handler);
    handler->removeReference();
    hkTrackerRefPtrLayoutHandler *pTrackerRefPtrLayoutHandler = new hkTrackerRefPtrLayoutHandler;
    addHandler("hkRefPtr", pTrackerRefPtrLayoutHandler);
    pTrackerRefPtrLayoutHandler->removeReference();
    hkTrackerStringPtrLayoutHandler *pTrackerStringPtrLayoutHandler = new hkTrackerStringPtrLayoutHandler;
    addHandler("hkStringPtr", pTrackerStringPtrLayoutHandler);
    pTrackerStringPtrLayoutHandler->removeReference();
    hkTrackerPadSpuLayoutHandler *pTrackerPadSpuLayoutHandler = new hkTrackerPadSpuLayoutHandler;
    addHandler("hkPadSpu", pTrackerPadSpuLayoutHandler);
    pTrackerPadSpuLayoutHandler->removeReference();
    hkTrackerQueueLayoutHandler *pTrackerQueueLayoutHandler = new hkTrackerQueueLayoutHandler;
    addHandler("hkQueue", pTrackerQueueLayoutHandler);
    pTrackerQueueLayoutHandler->removeReference();
    hkTrackerStringMapLayoutHandler *pTrackerStringMapLayoutHandler = new hkTrackerStringMapLayoutHandler;
    addHandler("hkStringMap", pTrackerStringMapLayoutHandler);
    addHandler("hkStorageStringMap", pTrackerStringMapLayoutHandler);
    pTrackerStringMapLayoutHandler->removeReference();
    hkTrackerPointerMapLayoutHandler *pTrackerPointerMapLayoutHandler = new hkTrackerPointerMapLayoutHandler;
    addHandler("hkPointerMap", pTrackerPointerMapLayoutHandler);
    addHandler("hkPointerMultiMap", pTrackerPointerMapLayoutHandler);
    pTrackerPointerMapLayoutHandler->removeReference();
    hkTrackerJobQueueLayoutHandler *pTrackerJobQueueLayoutHandler = new hkTrackerJobQueueLayoutHandler;
    addHandler("hkJobQueue", pTrackerJobQueueLayoutHandler);
    pTrackerJobQueueLayoutHandler->removeReference();
    hkTrackerJobQueueDynamicDataLayoutHandler *pTrackerJobQueueDynamicDataLayoutHandler = new hkTrackerJobQueueDynamicDataLayoutHandler;
    addHandler("hkJobQueue::DynamicData", pTrackerJobQueueDynamicDataLayoutHandler);
    pTrackerJobQueueDynamicDataLayoutHandler->removeReference();
    hkTrackerSetLayoutHandler *pTrackerSetLayoutHandler = new hkTrackerSetLayoutHandler;
    addHandler("hkSet", pTrackerSetLayoutHandler);
    pTrackerSetLayoutHandler->removeReference();
    hkTrackerFlagsLayoutHandler *pTrackerFlagsLayoutHandler = new hkTrackerFlagsLayoutHandler;
    addHandler("hkFlags", pTrackerFlagsLayoutHandler);
    pTrackerFlagsLayoutHandler->removeReference();
    hkTrackerEnumLayoutHandler *pTrackerEnumLayoutHandler = new hkTrackerEnumLayoutHandler;
    addHandler("hkEnum", pTrackerEnumLayoutHandler);
    pTrackerEnumLayoutHandler->removeReference();
}

hkTrackerLayoutCalculator::~hkTrackerLayoutCalculator() {
    clear();
}

void hkTrackerLayoutCalculator::clear() {
    Dummy *iter = m_handlers.getIterator();
    for (; m_handlers.isValid(iter); iter = m_handlers.getNext(iter)) {
        hkTrackerLayoutHandler *handler = m_handlers.getValue(iter);
        handler->removeReference();
    }
    m_handlers.clear();
    Dummy *pDummy = m_layoutMap.getIterator();
    for (; m_layoutMap.isValid(pDummy); pDummy = m_layoutMap.getNext(pDummy)) {
        const hkTrackerTypeLayout *layout = m_layoutMap.getValue(pDummy);
        const_cast<hkTrackerTypeLayout *>(layout)->removeReference();
    }
    m_layoutMap.clear();
}

void hkTrackerLayoutCalculator::setLayout(const hkTrackerTypeTreeNode *node, const hkTrackerTypeLayout *layout) {
    Dummy *iter = m_layoutMap.findKey(node);
    if (m_layoutMap.isValid(iter)) {
        const hkTrackerTypeLayout *old = m_layoutMap.getValue(iter);
        const_cast<hkTrackerTypeLayout *>(old)->removeReference();
    }
    const_cast<hkTrackerTypeLayout *>(layout)->addReference();
    m_layoutMap.insert(node, layout);
}

unsigned __int64 hkTrackerLayoutCalculator::calcBasicSize(hkTrackerTypeTreeNode::Type type) {
    switch (type) {
    case hkTrackerTypeTreeNode::TYPE_INT8:
    case hkTrackerTypeTreeNode::TYPE_UINT8:
    case hkTrackerTypeTreeNode::TYPE_BOOL:
        return 1;
    case hkTrackerTypeTreeNode::TYPE_INT16:
    case hkTrackerTypeTreeNode::TYPE_UINT16:
        return 2;
    case hkTrackerTypeTreeNode::TYPE_INT32:
    case hkTrackerTypeTreeNode::TYPE_UINT32:
    case hkTrackerTypeTreeNode::TYPE_FLOAT32:
        return 4;
    case hkTrackerTypeTreeNode::TYPE_POINTER:
    case hkTrackerTypeTreeNode::TYPE_REFERENCE:
    case hkTrackerTypeTreeNode::TYPE_INT64:
    case hkTrackerTypeTreeNode::TYPE_UINT64:
    case hkTrackerTypeTreeNode::TYPE_FLOAT64:
        return 8;
    default:
        return 0;
    }
}

unsigned __int64 hkTrackerLayoutCalculator::calcBasicAlignment(hkTrackerTypeTreeNode::Type type) {
    switch (type) {
    case hkTrackerTypeTreeNode::TYPE_INT8:
    case hkTrackerTypeTreeNode::TYPE_UINT8:
    case hkTrackerTypeTreeNode::TYPE_BOOL:
        return 1;
    case hkTrackerTypeTreeNode::TYPE_INT16:
    case hkTrackerTypeTreeNode::TYPE_UINT16:
        return 2;
    case hkTrackerTypeTreeNode::TYPE_INT32:
    case hkTrackerTypeTreeNode::TYPE_UINT32:
    case hkTrackerTypeTreeNode::TYPE_FLOAT32:
        return 4;
    case hkTrackerTypeTreeNode::TYPE_POINTER:
    case hkTrackerTypeTreeNode::TYPE_REFERENCE:
    case hkTrackerTypeTreeNode::TYPE_INT64:
    case hkTrackerTypeTreeNode::TYPE_UINT64:
    case hkTrackerTypeTreeNode::TYPE_FLOAT64:
        return 8;
    default:
        return 0;
    }
}

void hkTrackerLayoutCalculator::getReferences(hkTrackerLayoutBlock *block, hkArray<const hkTrackerLayoutBlock *,
    hkContainerTempAllocator> &newBlocks) {
    if (block->m_arraySize > 1) {
        unsigned __int64 size = calcTypeSize(block->m_type);
        const char *cur = static_cast<const char *>(block->m_start);
        for (int i = 0; i < block->m_arraySize; ++i) {
            getReferencesRecursive(block, cur, block->m_type, newBlocks);
            cur += size;
        }
    } else {
        getReferencesRecursive(block, block->m_start, block->m_type, newBlocks);
    }
}

void hkTrackerLayoutCalculator::calcMembers(const hkTrackerTypeTreeNode *type, unsigned __int64 size,
    hkArray<hkTrackerTypeLayout::Member, hkContainerHeapAllocator> &membersOut, int baseIndex, int flags) {
    if (!type) {
        hkTrackerTypeLayout::Member &member = membersOut.expandOne();
        member.m_name = 0;
        member.m_offset = baseIndex;
        member.m_type = 0;
        member.m_size = size;
        member.m_flags = flags;
        return;
    }
    switch (type->m_type) {
    case hkTrackerTypeTreeNode::TYPE_NAMED:
    case hkTrackerTypeTreeNode::TYPE_CLASS:
    case hkTrackerTypeTreeNode::TYPE_CLASS_TEMPLATE: {
        const hkTrackerTypeLayout *layout = getLayout(type);
        if (layout) {
            for (int i = 0; i < layout->m_members.getSize(); ++i)
                calcMembers(layout->m_members[i].m_type, layout->m_members[i].m_size, membersOut,
                    baseIndex + layout->m_members[i].m_offset, flags | layout->m_members[i].m_flags);
        }
        break;
    }
    case hkTrackerTypeTreeNode::TYPE_POINTER:
    case hkTrackerTypeTreeNode::TYPE_REFERENCE: {
        hkTrackerTypeLayout::Member &rMember = membersOut.expandOne();
        rMember.m_name = 0;
        rMember.m_offset = baseIndex;
        rMember.m_type = type;
        rMember.m_size = 8;
        rMember.m_flags = flags;
        break;
    }
    case hkTrackerTypeTreeNode::TYPE_ARRAY: {
        int count = type->m_dimension;
        const hkTrackerTypeTreeNode *element = type->m_contains;
        unsigned __int64 stride = calcTypeSize(element);
        if (stride >= 8) {
            int offset = baseIndex;
            for (int j = 0; j < count; ++j) {
                calcMembers(element, stride, membersOut, offset, flags);
                offset += static_cast<int>(stride);
            }
        }
        break;
    }
    }
}
