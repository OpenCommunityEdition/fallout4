inline unsigned short NiTriBasedGeom::GetActiveTriangleCount() const {
    return ((NiTriBasedGeomData *)m_spModelData.getPtr())->GetActiveTriangleCount();
}
