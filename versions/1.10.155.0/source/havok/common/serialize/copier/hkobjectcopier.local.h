#pragma once

class hkClass;
class hkClassMember;

namespace `anonymous-namespace' {

template <class T>
struct ObjectCopier_DummyArray {
    T * data;
    int size;
    int capAndFlags;
};

struct ObjectCopier_DummyHomogeneousArray {
    hkClass * klass;  // 0x0
    void * data;  // 0x8
    int size;  // 0x10
};

struct RelArrayFixup {
    const hkClassMember * memberIn;  // 0x0
    const hkClassMember * memberOut;  // 0x8
    int position;  // 0x10
    const void * pointer;  // 0x18
    unsigned short size;  // 0x20
};

}  // namespace `anonymous-namespace'
