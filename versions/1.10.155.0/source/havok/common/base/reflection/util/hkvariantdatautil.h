#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/reflection/hkclassmember.h"

class hkBool;
class hkClass;
class hkClassNameRegistry;
class hkHalf;
class hkTypeInfoRegistry;
class hkVtableClassRegistry;
struct hkContainerHeapAllocator;
struct hkStridedBasicArray;
struct hkVariant;
template <class T, class Allocator> class hkArray;

struct hkStridedBasicArray {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStridedBasicArray);
    hkClassMember::Type m_type;
    int m_tupleSize;
    void *m_data;
    int m_size;
    int m_stride;
};

struct hkVariantDataUtil {
    static float getReal(hkClassMember::Type, const void *);
    static void setReal(hkClassMember::Type, void *, float);
    static void setHalf(hkClassMember::Type, void *, hkHalf);
    static __int64 getInt(hkClassMember::Type, hkClassMember::Type, const void *);
    static __int64 getInt(hkClassMember::Type, const void *);
    static void setInt(hkClassMember::Type, hkClassMember::Type, void *, __int64);
    static void setInt(hkClassMember::Type, void *, __int64);
    static const char *getString(hkClassMember::Type, const void *);
    static void setString(hkClassMember::Type, void *, const char *);
    static hkBool needsConstruction(const hkTypeInfoRegistry *, hkClassMember &);
    static void newInstance(const hkClass &, void *);
    static void deleteInstance(const hkTypeInfoRegistry *, const hkClass &, void *);
    static void finishObject(const hkTypeInfoRegistry *, const hkClass &, void *);
    static void finishObjectWithoutTracker(const hkTypeInfoRegistry *, const hkClass &, void *);
    static void newArray(const hkTypeInfoRegistry *, hkClassMember::Type, const hkClass *, void *, int, int);
    static void newArray(const hkTypeInfoRegistry *, const hkClass &, void *, int, int);
    static void finishObjectArray(const hkTypeInfoRegistry *, const hkClass &, void *, int, int);
    static void deleteArray(const hkTypeInfoRegistry *, hkClassMember::Type, const hkClass *, void *, int, int);
    static void deleteArray(const hkTypeInfoRegistry *, const hkClass &, void *, int, int);
    static void clearArray(const hkTypeInfoRegistry *, void *, hkClassMember::Type, const hkClass *);
    static void *setArraySize(const hkTypeInfoRegistry *, void *, hkClassMember::Type, const hkClass *, int);
    static int getArraySize(void *);
    static void *reserveArray(void *, hkClassMember::Type, const hkClass *, int);
    static unsigned __int64 calcElementSize(hkClassMember::Type, hkClassMember::Type, const hkClass *, int);
    static int calcElementSize(hkClassMember::Type, const hkClass *);
    static int calcNumReals(hkClassMember::Type, int);
    static void setReals(hkClassMember::Type, int, const float *, void *, int);
    static const float *getReals(hkClassMember::Type, int, const void *, hkArray<unsigned char, hkContainerHeapAllocator> &);
    static void setObject(const hkVariant &, hkClassMember::Type, void *);
    static hkVariant getObject(hkClassMember::Type, const hkClass *, const hkVtableClassRegistry *, const hkClassNameRegistry *, const void *);
    static const hkClass *findMostDerivedClass(const void *, const hkVtableClassRegistry *, const hkClassNameRegistry *);
    static hkVariant getVariantWithMostDerivedClass(const hkClass *, const void *, const hkVtableClassRegistry *, const hkClassNameRegistry *);
    static void setPointer(const hkClass &, void *, void **, hkBool);
    static unsigned __int64 calcBasicElementSize(hkClassMember::Type, const hkClass *);
    static void convertTypeToInt32Array(hkClassMember::Type, const void *, int *, int);
    static void convertInt32ToTypeArray(const int *, hkClassMember::Type, void *, int);
    static void convertUint32ToTypeArray(const unsigned int *, hkClassMember::Type, void *, int);
    static void convertInt64ToTypeArray(const __int64 *, hkClassMember::Type, void *, int);
    static void convertTypeToBoolArray(hkClassMember::Type, const void *, hkBool *, int);
    static void convertBoolToTypeArray(const hkBool *, hkClassMember::Type, void *, int);
    static void convertTypeToTypeArray(hkClassMember::Type, const void *, hkClassMember::Type, void *, int);
    static void stridedCopy(const void *, int, void *, int, int, int);
    static void convertArray(const hkStridedBasicArray &, const hkStridedBasicArray &);
};
