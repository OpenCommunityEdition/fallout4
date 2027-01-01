// @f4 0x142577b10
// std::_Tree<std::_Tmap_traits<unsigned __int64,BSPlatform::BSAsyncRequestBase *,std::less<unsigned __int64>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> >,0> >::_I   xtree:1836
#include <map>

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
void MemoryManager_Deallocate(MemoryManager *, void *, bool);

template <class T> class RequestAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef RequestAllocator<U> other; };
    RequestAllocator() {}
    template <class U> RequestAllocator(const RequestAllocator<U> &) {}

    T *allocate(size_t count) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        T *block = static_cast<T *>(MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(T), 0, false));
        if (!block)
            std::_Xbad_alloc();
        return block;
    }
    void deallocate(T *block, size_t) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

// src: the platform request registry inserts a request ID and a polymorphic request object.
namespace BSPlatform { class BSAsyncRequestBase; }
typedef unsigned __int64 RequestID;
typedef BSPlatform::BSAsyncRequestBase *Request;
typedef std::pair<const RequestID, Request> RequestEntry;
typedef std::map<RequestID, Request, std::less<RequestID>, RequestAllocator<RequestEntry> >::_Mybase RequestTree;
template RequestTree::iterator RequestTree::_Insert_at<RequestEntry &, RequestTree::_Nodeptr>(
    bool, RequestTree::_Nodeptr, RequestEntry &, RequestTree::_Nodeptr);
