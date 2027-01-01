#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hksignalslots.hxx"
#include "havok/physics/physics/dynamics/body/hknpbodyquality.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hknpBodyQualityId;
struct hknpBodyQualityLibraryCinfo;

struct hknpBodyQualityLibraryCinfo {
    hknpBodyQualityLibraryCinfo();
    float m_unitScale;
    hkBool m_enableWeldingForDefaultObjects;
    hkBool m_enableWeldingForCriticalObjects;
    hkBool m_enableContactCaching;
};

class hknpBodyQualityLibrary : public hkReferencedObject {
public:
    struct QualityModifiedSignal : public hkSignal1<hknpBodyQualityId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(QualityModifiedSignal);
        template <class T>
        hkSlot *implicitSubscribe(T *object, const char *name) { return subscribe(object, &T::onQualityModifiedSignal, name); }
        QualityModifiedSignal(const QualityModifiedSignal &);
        QualityModifiedSignal() : hkSignal1<hknpBodyQualityId>("QualityModifiedSignal") {}
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpBodyQualityLibrary);
    static const hkClass &staticClass();
    hknpBodyQualityLibrary(hkFinishLoadedObjectFlag);
    hknpBodyQualityLibrary();
    void initialize(const hknpBodyQualityLibraryCinfo &);
    const hknpBodyQuality *getBuffer() const { return m_qualities; }
    int getCapacity() const { return 32; }
    const hknpBodyQuality &getEntry(hknpBodyQualityId id) const;
    void updateEntry(hknpBodyQualityId id, const hknpBodyQuality &quality);
    static const hkInternalClassMember Members[];
    QualityModifiedSignal m_qualityModifiedSignal;
protected:
    hknpBodyQuality m_qualities[32];
};

#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.inl"
