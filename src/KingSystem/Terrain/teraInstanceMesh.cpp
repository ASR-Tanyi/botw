#include "KingSystem/Terrain/teraInstanceMesh.h"
#include <basis/seadNew.h>
#include <iterator>

namespace ksys::tera {

namespace {

struct TypeInfo {
    u32 seed;
    s32 num_instances;
    s32 vertex_stride;
    s32 _c;
    const InstanceMesh::Lod* lods;
    bool _18;
    bool _19;
    s32 _1c;
    f32 _20;
};
KSYS_CHECK_SIZE_NX150(TypeInfo, 0x28);

constexpr InstanceMesh::Lod sTurfLods[] = {{3, 1}, {3, 1}};
constexpr InstanceMesh::Lod sPetalLods[] = {{5, 4}, {5, 4}};
constexpr InstanceMesh::Lod sNormalLods[] = {{4, 2}, {4, 2}};
constexpr InstanceMesh::Lod sLongLods[] = {{4, 2}, {4, 2}};
constexpr InstanceMesh::Lod sStoneLods[] = {{12, 20}, {12, 20}};
constexpr InstanceMesh::Lod sFallenLeavesLods[] = {{5, 3}, {6, 4}};
constexpr InstanceMesh::Lod sFallenLeavesWaterLods[] = {{5, 3}, {6, 4}};
constexpr InstanceMesh::Lod sCrossLods[] = {{4, 2}, {4, 2}};
constexpr InstanceMesh::Lod sShellLods[] = {{5, 4}, {5, 4}};
constexpr InstanceMesh::Lod sChipsLods[] = {{8, 6}, {8, 6}};

/// Indexed by InstanceMesh::Type.
const TypeInfo sTypeInfos[] = {
    {0x1234567, 80 * 80, 8, 0, sTurfLods, true, true, 5, 0.5f},
    {0x11234567, 32 * 32, 12, 0, sPetalLods, true, false, 5, 0.5f},
    {0x21234567, 32 * 32, 12, 0, sNormalLods, true, false, 5, 0.5f},
    {0x31234567, 32 * 32, 12, 0, sLongLods, true, false, 5, 0.5f},
    {0x41234567, 16 * 16, 12, 0, sStoneLods, true, false, 5, 0.5f},
    {0x66666666, 32 * 32, 12, 0, sFallenLeavesLods, false, false, 5, 0.5f},
    {0x66666666, 32 * 32, 12, 0, sFallenLeavesWaterLods, false, false, 5, 0.5f},
    {0x61234567, 24 * 24, 4, 0, sCrossLods, true, true, 8, 0.2f},
    {0x71234567, 8 * 8, 12, 0, sShellLods, true, false, 8, 0.5f},
    {0x81234567, 16 * 16, 12, 0, sChipsLods, true, false, 8, 0.5f},
};

const InstanceMesh::Attribute sTurfAttributes[] = {
    {0x25, 0xb01, 0, 0, "_p0"},
    {0x26, 0xb02, 4, 1, "_n0"},
};

const InstanceMesh::Attribute sCrossAttributes[] = {
    {0x25, 0xb01, 0, 0, "_p0"},
};

const InstanceMesh::Attribute sStoneAttributes[] = {
    {0x25, 0xb01, 0, 0, "_p0"},
    {0x25, 0xb01, 4, 1, "_n0"},
    {0x26, 0xb02, 8, 2, "_t0"},
};

const InstanceMesh::Attribute sAttributes[] = {
    {0x25, 0xb01, 0, 0, "_p0"},
    {0x26, 0xb02, 4, 1, "_n0"},
    {0x25, 0xb01, 8, 2, "_t0"},
};

const InstanceMesh::Constant sConstants[] = {{4, 0}, {5, 1}};

const InstanceMesh::TextureInfo sTextures[] = {
    {"grass_wind_swell", 0}, {"grass_mow", 1},      {"grass_mow_wide", 2},
    {"grass_lie", 3},        {"grass_summary0", 4}, {"_a0", 5},
};

template <InstanceMesh::Type>
struct MeshData;

template <>
struct MeshData<InstanceMesh::Type::Turf> {
    static constexpr s32 cNumInstances = 80 * 80;
    static constexpr const auto& cAttributes = sTurfAttributes;
    static constexpr const auto& cLods = sTurfLods;
    static constexpr const char* getName() { return "Turf"; }
    static constexpr const char* getShaderName() { return "DrawTurf__Turf"; }
};

template <>
struct MeshData<InstanceMesh::Type::Petal> {
    static constexpr s32 cNumInstances = 32 * 32;
    static constexpr const auto& cAttributes = sAttributes;
    static constexpr const auto& cLods = sPetalLods;
    static constexpr const char* getName() { return "Petal"; }
    static constexpr const char* getShaderName() { return "DrawPetal__Petal"; }
};

template <>
struct MeshData<InstanceMesh::Type::Normal> {
    static constexpr s32 cNumInstances = 32 * 32;
    static constexpr const auto& cAttributes = sAttributes;
    static constexpr const auto& cLods = sNormalLods;
    static constexpr const char* getName() { return "Normal"; }
    static constexpr const char* getShaderName() { return "DrawNormal__Normal"; }
};

template <>
struct MeshData<InstanceMesh::Type::Long> {
    static constexpr s32 cNumInstances = 32 * 32;
    static constexpr const auto& cAttributes = sAttributes;
    static constexpr const auto& cLods = sLongLods;
    static constexpr const char* getName() { return "Long"; }
    static constexpr const char* getShaderName() { return "DrawLong__Long"; }
};

template <>
struct MeshData<InstanceMesh::Type::Stone> {
    static constexpr s32 cNumInstances = 16 * 16;
    static constexpr const auto& cAttributes = sStoneAttributes;
    static constexpr const auto& cLods = sStoneLods;
    static constexpr const char* getName() { return "Stone"; }
    static constexpr const char* getShaderName() { return "DrawStone__Stone"; }
};

template <>
struct MeshData<InstanceMesh::Type::FallenLeaves> {
    static constexpr s32 cNumInstances = 32 * 32;
    static constexpr const auto& cAttributes = sAttributes;
    static constexpr const auto& cLods = sFallenLeavesLods;
    static constexpr const char* getName() { return "FallenLeaves"; }
    static constexpr const char* getShaderName() { return "DrawFallenLeaves__FallenLeaves"; }
};

template <>
struct MeshData<InstanceMesh::Type::FallenLeavesWater> {
    static constexpr s32 cNumInstances = 32 * 32;
    static constexpr const auto& cAttributes = sAttributes;
    static constexpr const auto& cLods = sFallenLeavesWaterLods;
    static constexpr const char* getName() { return "FallenLeavesWater"; }
    static constexpr const char* getShaderName() {
        return "DrawFallenLeavesWater__FallenLeavesWater";
    }
};

template <>
struct MeshData<InstanceMesh::Type::Cross> {
    static constexpr s32 cNumInstances = 24 * 24;
    static constexpr const auto& cAttributes = sCrossAttributes;
    static constexpr const auto& cLods = sCrossLods;
    static constexpr const char* getName() { return "Cross"; }
    static constexpr const char* getShaderName() { return "DrawCross__Cross"; }
};

template <>
struct MeshData<InstanceMesh::Type::Shell> {
    static constexpr s32 cNumInstances = 8 * 8;
    static constexpr const auto& cAttributes = sAttributes;
    static constexpr const auto& cLods = sShellLods;
    static constexpr const char* getName() { return "Shell"; }
    static constexpr const char* getShaderName() { return "DrawShell__Shell"; }
};

template <>
struct MeshData<InstanceMesh::Type::Chips> {
    static constexpr s32 cNumInstances = 16 * 16;
    static constexpr const auto& cAttributes = sAttributes;
    static constexpr const auto& cLods = sChipsLods;
    static constexpr const char* getName() { return "Chips"; }
    static constexpr const char* getShaderName() { return "DrawChips__Chips"; }
};

}  // namespace

InstanceMesh::~InstanceMesh() {
    _38.freeBuffer();
    _48.freeBuffer();
    _58.freeBuffer();
    _68.freeBuffer();
    if (_80) {
        delete[] _80;
        _78 = 0;
        _7c = 0;
        _80 = nullptr;
    }
}

void InstanceMesh::init(agl::VertexAttribute* vertex_attribute, agl::IndexStream* index_stream,
                        sead::Heap* heap) {
    mVertexAttribute = vertex_attribute;
    mIndexStream = index_stream;
    mFlags.set(0x20000000);
    init_(0, 0);

    _38.tryAllocBuffer(getNumLods(), heap);
    _48.tryAllocBuffer(getNumLods(), heap);
    _58.tryAllocBuffer(getNumLods(), heap);
    _68.tryAllocBuffer(getNumLods(), heap);

    const s32 num_lods = getNumLods();
    if (num_lods > 0) {
        if (auto* buffer = new (heap, sizeof(void*), std::nothrow) u32[num_lods * 16]) {
            _78 = num_lods;
            _7c = 16;
            _80 = buffer;
        }
    }
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::calcNumVertices() const {
    using Data = MeshData<MeshType>;
    s32 num_vertices = 0;
    for (s32 i = 0; i < getNumLods(); ++i) {
        const s32 num_vertices_per_side = Data::cLods[i].num_vertices;
        const auto type = getType();
        const s32 num_sides = type == Type::Turf || type == Type::Cross ? 2 : 1;
        num_vertices += num_vertices_per_side * num_sides * Data::cNumInstances;
    }
    return num_vertices;
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::calcNumIndices() const {
    using Data = MeshData<MeshType>;
    s32 num_indices = 0;
    for (s32 i = 0; i < getNumLods(); ++i)
        num_indices += Data::cLods[i].num_triangles * 3 * Data::cNumInstances;
    return num_indices;
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::calcVertexBufferSize() const {
    return getVertexStride() * mNumVertices;
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::calcIndexBufferSize() const {
    return mNumIndices * sizeof(u16);
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::getVertexStride() const {
    return sTypeInfos[s32(getType())].vertex_stride;
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::getNumLods() const {
    using Data = MeshData<MeshType>;
    return std::size(Data::cLods);
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::getNumAttributes() const {
    using Data = MeshData<MeshType>;
    return std::size(Data::cAttributes);
}

template <InstanceMesh::Type MeshType>
u32 InstanceMeshImpl<MeshType>::getAttributeFormat(s32 idx) const {
    using Data = MeshData<MeshType>;
    return Data::cAttributes[idx].format;
}

template <InstanceMesh::Type MeshType>
u32 InstanceMeshImpl<MeshType>::getAttributeOffset(s32 idx) const {
    using Data = MeshData<MeshType>;
    return Data::cAttributes[idx].offset;
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::getAttributeBufferIndex(s32 idx) const {
    using Data = MeshData<MeshType>;
    return Data::cAttributes[idx].buffer_index;
}

template <InstanceMesh::Type MeshType>
const char* InstanceMeshImpl<MeshType>::getAttributeName(s32 idx) const {
    using Data = MeshData<MeshType>;
    return Data::cAttributes[idx].name;
}

template <InstanceMesh::Type MeshType>
u32 InstanceMeshImpl<MeshType>::getAttributeType(s32 idx) const {
    using Data = MeshData<MeshType>;
    return Data::cAttributes[idx].type;
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::getNumConstants() const {
    return std::size(sConstants);
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::getConstant0(s32 idx) const {
    return sConstants[idx]._0;
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::getConstant4(s32 idx) const {
    return sConstants[idx]._4;
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::getNumTextures() const {
    return std::size(sTextures);
}

template <InstanceMesh::Type MeshType>
const char* InstanceMeshImpl<MeshType>::getTextureName(s32 idx) const {
    return sTextures[idx].name;
}

template <InstanceMesh::Type MeshType>
s32 InstanceMeshImpl<MeshType>::getTextureIndex(s32 idx) const {
    return sTextures[idx].index;
}

template <InstanceMesh::Type MeshType>
const char* InstanceMeshImpl<MeshType>::getShaderName() const {
    using Data = MeshData<MeshType>;
    return Data::getShaderName();
}

template <InstanceMesh::Type MeshType>
const char* InstanceMeshImpl<MeshType>::getName() const {
    using Data = MeshData<MeshType>;
    return Data::getName();
}

template <InstanceMesh::Type MeshType>
f32 InstanceMeshImpl<MeshType>::getInstanceRatio() const {
    using Data = MeshData<MeshType>;
    return 1.0f / Data::cNumInstances;
}

template <InstanceMesh::Type MeshType>
InstanceMesh::Type InstanceMeshImpl<MeshType>::getType() const {
    return MeshType;
}

void InstanceMeshTurf::makeIndices(u16* indices, s32 lod, u16 base_vertex) const {
    for (u32 i = 0; i < sTurfLods[lod].num_triangles; ++i) {
        *indices++ = base_vertex + i;
        *indices++ = base_vertex + i + 1;
        *indices++ = base_vertex + i + 2;
    }
}

// NON_MATCHING: regalloc (address of the number of triangles)
void InstanceMeshCross::makeIndices(u16* indices, s32 lod, u16 base_vertex) const {
    for (u16 i = 0; i < sCrossLods[lod].num_triangles; ++i) {
        if (i == 1) {
            *indices++ = base_vertex + 1;
            *indices++ = base_vertex + 2;
            *indices++ = base_vertex + 3;
        } else if (i == 0) {
            *indices++ = base_vertex;
            *indices++ = base_vertex + 1;
            *indices++ = base_vertex + 2;
        }
    }
}

// NON_MATCHING: regalloc (address of the number of triangles)
void InstanceMeshPetal::makeIndices(u16* indices, s32 lod, u16 base_vertex) const {
    for (u32 i = 0; i < sPetalLods[lod].num_triangles; ++i) {
        const bool is_last = i == u32(sPetalLods[lod].num_triangles - 1);
        *indices++ = base_vertex;
        *indices++ = base_vertex + i + 1;
        *indices++ = is_last ? base_vertex + 1 : base_vertex + i + 2;
    }
}

void InstanceMeshNormal::makeIndices(u16* indices, s32 lod, u16 base_vertex) const {
    for (u16 i = 0; i < sNormalLods[lod].num_triangles; ++i) {
        switch (i) {
        case 0:
            *indices++ = base_vertex;
            *indices++ = base_vertex + 1;
            *indices++ = base_vertex + 2;
            break;
        case 1:
            *indices++ = base_vertex + 2;
            *indices++ = base_vertex + 3;
            *indices++ = base_vertex;
            break;
        default:
            break;
        }
    }
}

void InstanceMeshLong::makeIndices(u16* indices, s32 lod, u16 base_vertex) const {
    for (u16 i = 0; i < sLongLods[lod].num_triangles; ++i) {
        switch (i) {
        case 0:
            *indices++ = base_vertex;
            *indices++ = base_vertex + 1;
            *indices++ = base_vertex + 2;
            break;
        case 1:
            *indices++ = base_vertex + 2;
            *indices++ = base_vertex + 3;
            *indices++ = base_vertex;
            break;
        default:
            break;
        }
    }
}

// NON_MATCHING: regalloc
void InstanceMeshStone::makeIndices(u16* indices, s32 lod, u16 base_vertex) const {
    for (u32 i = 0; i < sStoneLods[lod].num_triangles; ++i) {
        if (i < 5) {
            if (i == 4) {
                *indices++ = base_vertex;
                *indices++ = base_vertex + i + 1;
                *indices++ = base_vertex + 1;
            } else {
                *indices++ = base_vertex;
                *indices++ = base_vertex + i + 1;
                *indices++ = base_vertex + i + 2;
            }
        } else if (i < 10) {
            const u16 j = i - 5;
            if (i == 9) {
                *indices++ = base_vertex + 1;
                *indices++ = base_vertex + j + 1;
                *indices++ = base_vertex + j + 6;
            } else {
                *indices++ = base_vertex + j + 2;
                *indices++ = base_vertex + j + 1;
                *indices++ = base_vertex + j + 6;
            }
        } else if (i < 15) {
            const u16 j = i - 10;
            if (i == 14) {
                *indices++ = base_vertex + j + 6;
                *indices++ = base_vertex + 6;
                *indices++ = base_vertex + 1;
            } else {
                *indices++ = base_vertex + j + 6;
                *indices++ = base_vertex + j + 7;
                *indices++ = base_vertex + j + 2;
            }
        } else if (i < 20) {
            const u16 j = i - 15;
            if (i == 19) {
                *indices++ = base_vertex + 6;
                *indices++ = base_vertex + j + 6;
                *indices++ = base_vertex + 11;
            } else {
                *indices++ = base_vertex + j + 7;
                *indices++ = base_vertex + j + 6;
                *indices++ = base_vertex + 11;
            }
        }
    }
}

void InstanceMeshFallenLeaves::makeIndices(u16* indices, s32 lod, u16 base_vertex) const {
    for (u32 i = 0; i < sFallenLeavesLods[lod].num_triangles; ++i) {
        *indices++ = base_vertex;
        *indices++ = base_vertex + i + 1;
        *indices++ = base_vertex + i + 2;
    }
}

void InstanceMeshFallenLeavesWater::makeIndices(u16* indices, s32 lod, u16 base_vertex) const {
    for (u32 i = 0; i < sFallenLeavesWaterLods[lod].num_triangles; ++i) {
        *indices++ = base_vertex;
        *indices++ = base_vertex + i + 1;
        *indices++ = base_vertex + i + 2;
    }
}

// NON_MATCHING: regalloc (address of the number of triangles)
void InstanceMeshShell::makeIndices(u16* indices, s32 lod, u16 base_vertex) const {
    for (u32 i = 0; i < sShellLods[lod].num_triangles; ++i) {
        const bool is_last = i == u32(sShellLods[lod].num_triangles - 1);
        *indices++ = base_vertex;
        *indices++ = base_vertex + i + 1;
        *indices++ = is_last ? base_vertex + 1 : base_vertex + i + 2;
    }
}

void InstanceMeshChips::makeIndices(u16* indices, s32 lod, u16 base_vertex) const {
    for (u32 i = 0; i < sChipsLods[lod].num_triangles; ++i) {
        *indices++ = base_vertex + i;
        *indices++ = base_vertex + i + 1;
        *indices++ = base_vertex + i + 2;
    }
}

}  // namespace ksys::tera
