inline NiPoint3 NiPSysVortexFieldModifier::VortexDirection(NiPoint3 &kVortexPos, NiPoint3 &kDirection, NiPoint3 &kParticle) {
    NiPoint3 kOffset = kParticle - kVortexPos;
    kOffset -= kDirection * (kDirection * kOffset);

    if (kOffset == NiPoint3::ZERO) {
        return kOffset;
    }

    return kDirection.UnitCross(kOffset);
}
