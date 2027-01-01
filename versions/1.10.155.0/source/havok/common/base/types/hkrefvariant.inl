#pragma once

inline hkRefVariant::hkRefVariant() {}

inline hkRefVariant::hkRefVariant(const hkReferencedObject *o) : hkRefPtr<hkReferencedObject>(const_cast<hkReferencedObject *>(o)) {}

inline hkRefVariant::hkRefVariant(const hkRefVariant &v) : hkRefPtr<hkReferencedObject>(v) {}

inline hkRefVariant::hkRefVariant(hkFinishLoadedObjectFlag f) : hkRefPtr<hkReferencedObject>(f) {}

inline void hkRefVariant::operator=(const hkRefVariant &v) {
    if (this != &v) {
        hkRefPtr<hkReferencedObject>::operator=(v);
    }
}

inline void hkRefVariant::operator=(const hkReferencedObject *o) {
    hkRefPtr<hkReferencedObject>::operator=(const_cast<hkReferencedObject *>(o));
}
