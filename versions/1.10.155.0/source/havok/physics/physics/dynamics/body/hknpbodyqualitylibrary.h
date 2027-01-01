#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hknpBodyQualityId;
struct hknpBodyQualityLibraryCinfo;

struct hknpBodyQualityLibraryCinfo {
    hknpBodyQualityLibraryCinfo();
    float m_unitScale;  // 0x0
    hkBool m_enableWeldingForDefaultObjects;  // 0x4
    hkBool m_enableWeldingForCriticalObjects;  // 0x5
    hkBool m_enableContactCaching;  // 0x6
};

class hknpBodyQualityLibrary : public hkReferencedObject {
public:
    struct QualityModifiedSignal : public hkSignal1<hknpBodyQualityId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        QualityModifiedSignal(const hknpBodyQualityLibrary::QualityModifiedSignal &);
        QualityModifiedSignal();
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpBodyQualityLibrary(hkFinishLoadedObjectFlag);
    hknpBodyQualityLibrary();
    void initialize(const hknpBodyQualityLibraryCinfo &);
    const hknpBodyQuality * getBuffer() const;
    int getCapacity() const;
    const hknpBodyQuality & getEntry(hknpBodyQualityId) const;
    void updateEntry(hknpBodyQualityId id, const hknpBodyQuality & quality);
    static const hkInternalClassMember Members[0];
    hknpBodyQualityLibrary::QualityModifiedSignal m_qualityModifiedSignal;  // 0x10
protected:
    hknpBodyQuality m_qualities[32];  // 0x20
};
