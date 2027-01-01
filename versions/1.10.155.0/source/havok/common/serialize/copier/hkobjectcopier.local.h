#pragma once

class hkClass;
class hkClassMember;

namespace  {

template <class T>
struct ObjectCopier_DummyArray {
    T *data;
    int size;
    int capAndFlags;
};

struct ObjectCopier_DummyHomogeneousArray {
    hkClass *klass;
    void *data;
    int size;
};

struct RelArrayFixup {
    const hkClassMember *memberIn;
    const hkClassMember *memberOut;
    int position;
    const void *pointer;
    unsigned short size;
};

}  // namespace
