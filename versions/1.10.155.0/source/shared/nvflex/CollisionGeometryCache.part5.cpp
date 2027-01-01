// @f4 0x140258870
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Insert_at<std::pair<char const * const,double> &,std::_Tree_node<s   xtree:1836
#include <map>

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
void MemoryManager_Deallocate(MemoryManager *, void *, bool);

template <class T> class ProfileAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef ProfileAllocator<U> other; };
    ProfileAllocator() {}
    template <class U> ProfileAllocator(const ProfileAllocator<U> &) {}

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

// src: profiling scope names map to accumulated double-precision times.
typedef const char *ProfileName;
typedef std::pair<const ProfileName, double> ProfileTime;
typedef std::map<ProfileName, double, std::less<ProfileName>, ProfileAllocator<ProfileTime> >::_Mybase ProfileTree;
template ProfileTree::iterator ProfileTree::_Insert_at<ProfileTime &, ProfileTree::_Nodeptr>(
    bool, ProfileTree::_Nodeptr, ProfileTime &, ProfileTree::_Nodeptr);
