#pragma once

namespace hkAlgorithm { struct ListElement; }

namespace hkAlgorithm {

struct ListElement {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkAlgorithm::ListElement * next;  // 0x0
};

}  // namespace hkAlgorithm
