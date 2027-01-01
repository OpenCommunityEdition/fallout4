#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBool;
class hkpMoppCode;
struct hkContainerHeapAllocator;

class hkpMoppDebugger : public hkReferencedObject, public hkSingleton<hkpMoppDebugger> {
public:
    class hkpMoppPath {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppPath);
        char m_path[256];
    };
    struct hkpDbgQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDbgQuery);
        int m_primitiveOffset;
        unsigned int m_properties[16];
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppDebugger);
protected:
    void addHit(unsigned int, const unsigned int *, unsigned __int64);
    void queryTriOnTree(hkpDbgQuery *, const unsigned char *, int, char *, int, int);
    void errorOccured();
public:
    hkpMoppDebugger();
    void initUsingCodeAndTri(const hkpMoppCode *, const int);
    void initDisabled();
    hkBool find();
    void startRecurse();
    int recurseLeft();
    int recurseRight();
    void pop(int);
    void rejectLeft();
    void rejectRight();
protected:
    hkArray<hkpMoppPath, hkContainerHeapAllocator> m_paths;
    int m_searchTriIndex;
    int m_searchDepth;
    char *m_searchPath;
    char m_currentPath[256];
    int m_currentDepth;
    const hkpMoppCode *m_moppCode;
    hkPadSpu<int> m_reindexingMask;
};
