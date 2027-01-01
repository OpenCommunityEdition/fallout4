#pragma once

template <class T>
__forceinline void hkTransformUtilImpl<T>::_computeMulInverse(const Transform &aTc, const Transform &bTc, Transform &tOut) {
    Rotation cTb;
    cTb._setTranspose(bTc.getRotation());
    Rotation aTb;
    hkVector4UtilImpl<T>::rotatePoints(aTc.getRotation(), reinterpret_cast<const Vector *>(&cTb), 3, reinterpret_cast<Vector *>(&aTb));
    Vector translation;
    translation._setRotatedDir(aTb, bTc.getTranslation());
    translation.setSub(aTc.getTranslation(), translation);
    tOut.setRotation(aTb);
    tOut.setTranslation(translation);
}

template <class T>
__forceinline void hkTransformUtilImpl<T>::_mulTransformTransform(const Transform &aTb, const Transform &bTc, Transform *tOut) {
    hkVector4UtilImpl<T>::rotatePoints(aTb.getRotation(), reinterpret_cast<const Vector *>(&bTc), 4, reinterpret_cast<Vector *>(tOut));
    tOut->getTranslation().setAdd(aTb.getTranslation(), tOut->getTranslation());
}
