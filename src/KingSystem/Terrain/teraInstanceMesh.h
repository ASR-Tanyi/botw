#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include "KingSystem/Terrain/teraMesh.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
class Random;
}  // namespace sead

namespace ksys::tera {

/// Mesh of a small object that is drawn many times on the terrain (e.g. a blade of grass).
/// The mesh contains the vertices and indices of all instances that belong to a patch.
// TODO: incomplete
class InstanceMesh : public Mesh {
    SEAD_RTTI_OVERRIDE(InstanceMesh, Mesh)
public:
    enum class Type : s32 {
        Turf = 0,
        Petal = 1,
        Normal = 2,
        Long = 3,
        Stone = 4,
        FallenLeaves = 5,
        FallenLeavesWater = 6,
        Cross = 7,
        Shell = 8,
        Chips = 9,
    };

    /// Describes a vertex attribute that is used by the shader.
    struct Attribute {
        u32 format;
        u32 type;
        u16 offset;
        s32 buffer_index;
        const char* name;
    };
    KSYS_CHECK_SIZE_NX150(Attribute, 0x18);

    struct TextureInfo {
        const char* name;
        s32 index;
    };

    struct Constant {
        s32 _0;
        s32 _4;
    };

    /// Size of a single instance.
    struct Lod {
        u16 num_vertices;
        u16 num_triangles;
    };

    InstanceMesh() = default;
    ~InstanceMesh() override;

    void init(agl::VertexAttribute* vertex_attribute, agl::IndexStream* index_stream,
              sead::Heap* heap);

    // 0x00000071012d4d3c
    void m7(void* a1, void* a2) override;

    virtual s32 calcVertexBufferSize() const = 0;
    virtual s32 calcIndexBufferSize() const = 0;
    virtual s32 getVertexStride() const = 0;
    virtual s32 getNumLods() const = 0;

    virtual s32 getNumAttributes() const = 0;
    virtual u32 getAttributeFormat(s32 idx) const = 0;
    virtual u32 getAttributeOffset(s32 idx) const = 0;
    virtual s32 getAttributeBufferIndex(s32 idx) const = 0;
    virtual const char* getAttributeName(s32 idx) const = 0;
    virtual u32 getAttributeType(s32 idx) const = 0;

    virtual s32 getNumConstants() const = 0;
    virtual s32 getConstant0(s32 idx) const = 0;
    virtual s32 getConstant4(s32 idx) const = 0;

    virtual s32 getNumTextures() const = 0;
    virtual const char* getTextureName(s32 idx) const = 0;
    virtual s32 getTextureIndex(s32 idx) const = 0;

    virtual const char* getShaderName() const = 0;
    virtual const char* getName() const = 0;
    /// @return 1 / (number of instances)
    virtual f32 getInstanceRatio() const = 0;
    virtual Type getType() const = 0;

    // 0x00000071012d4740
    virtual void drawLod(agl::DrawContext* context, s32 lod, s32 part, s32 a4, bool a5,
                         f32 ratio) const;
    // 0x00000071012d4bc4
    virtual void drawLodParts(agl::DrawContext* context, s32 lod, u32 parts, bool a4) const;

    /// Writes the vertices of one instance.
    virtual void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                              f32 a6) const = 0;
    /// Writes the indices of one instance.
    virtual void makeIndices(u16* indices, s32 lod, u16 base_vertex) const = 0;
    virtual void m32() {}
    virtual void m33() {}
    virtual bool m34() const { return false; }

protected:
    void* _30 = nullptr;
    sead::Buffer<u16> _38;
    sead::Buffer<u16> _48;
    sead::Buffer<u16> _58;
    sead::Buffer<u16> _68;
    /// Number of LODs and columns
    s32 _78 = 0;
    s32 _7c = 0;
    u32* _80 = nullptr;
    // TODO: display lists
};

/// Implements the functions of InstanceMesh that only depend on the constant data of a mesh type.
template <InstanceMesh::Type MeshType>
class InstanceMeshImpl : public InstanceMesh {
public:
    s32 calcNumVertices() const override;
    s32 calcNumIndices() const override;
    s32 calcVertexBufferSize() const override;
    s32 calcIndexBufferSize() const override;
    s32 getVertexStride() const override;
    s32 getNumLods() const override;

    s32 getNumAttributes() const override;
    u32 getAttributeFormat(s32 idx) const override;
    u32 getAttributeOffset(s32 idx) const override;
    s32 getAttributeBufferIndex(s32 idx) const override;
    const char* getAttributeName(s32 idx) const override;
    u32 getAttributeType(s32 idx) const override;

    s32 getNumConstants() const override;
    s32 getConstant0(s32 idx) const override;
    s32 getConstant4(s32 idx) const override;

    s32 getNumTextures() const override;
    const char* getTextureName(s32 idx) const override;
    s32 getTextureIndex(s32 idx) const override;

    const char* getShaderName() const override;
    const char* getName() const override;
    f32 getInstanceRatio() const override;
    Type getType() const override;
};

// TODO: makeVertices

class InstanceMeshTurf : public InstanceMeshImpl<InstanceMesh::Type::Turf> {
    SEAD_RTTI_OVERRIDE(InstanceMeshTurf, InstanceMesh)
public:
    void makeIndices(u16* indices, s32 lod, u16 base_vertex) const override;
    void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                      f32 a6) const override;
};

class InstanceMeshPetal : public InstanceMeshImpl<InstanceMesh::Type::Petal> {
    SEAD_RTTI_OVERRIDE(InstanceMeshPetal, InstanceMesh)
public:
    void makeIndices(u16* indices, s32 lod, u16 base_vertex) const override;
    void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                      f32 a6) const override;
};

class InstanceMeshNormal : public InstanceMeshImpl<InstanceMesh::Type::Normal> {
    SEAD_RTTI_OVERRIDE(InstanceMeshNormal, InstanceMesh)
public:
    void makeIndices(u16* indices, s32 lod, u16 base_vertex) const override;
    void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                      f32 a6) const override;
};

class InstanceMeshLong : public InstanceMeshImpl<InstanceMesh::Type::Long> {
    SEAD_RTTI_OVERRIDE(InstanceMeshLong, InstanceMesh)
public:
    void makeIndices(u16* indices, s32 lod, u16 base_vertex) const override;
    void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                      f32 a6) const override;
};

class InstanceMeshStone : public InstanceMeshImpl<InstanceMesh::Type::Stone> {
    SEAD_RTTI_OVERRIDE(InstanceMeshStone, InstanceMesh)
public:
    void makeIndices(u16* indices, s32 lod, u16 base_vertex) const override;
    void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                      f32 a6) const override;
};

class InstanceMeshFallenLeaves : public InstanceMeshImpl<InstanceMesh::Type::FallenLeaves> {
    SEAD_RTTI_OVERRIDE(InstanceMeshFallenLeaves, InstanceMesh)
public:
    void makeIndices(u16* indices, s32 lod, u16 base_vertex) const override;
    void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                      f32 a6) const override;
};

class InstanceMeshFallenLeavesWater
    : public InstanceMeshImpl<InstanceMesh::Type::FallenLeavesWater> {
    SEAD_RTTI_OVERRIDE(InstanceMeshFallenLeavesWater, InstanceMesh)
public:
    void makeIndices(u16* indices, s32 lod, u16 base_vertex) const override;
    void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                      f32 a6) const override;
};

class InstanceMeshCross : public InstanceMeshImpl<InstanceMesh::Type::Cross> {
    SEAD_RTTI_OVERRIDE(InstanceMeshCross, InstanceMesh)
public:
    void makeIndices(u16* indices, s32 lod, u16 base_vertex) const override;
    void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                      f32 a6) const override;
    bool m34() const override { return true; }
};

class InstanceMeshShell : public InstanceMeshImpl<InstanceMesh::Type::Shell> {
    SEAD_RTTI_OVERRIDE(InstanceMeshShell, InstanceMesh)
public:
    void makeIndices(u16* indices, s32 lod, u16 base_vertex) const override;
    void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                      f32 a6) const override;
};

class InstanceMeshChips : public InstanceMeshImpl<InstanceMesh::Type::Chips> {
    SEAD_RTTI_OVERRIDE(InstanceMeshChips, InstanceMesh)
public:
    void makeIndices(u16* indices, s32 lod, u16 base_vertex) const override;
    void makeVertices(void* vertices, s32 lod, s32 a3, void* a4, sead::Random* random,
                      f32 a6) const override;
};
}  // namespace ksys::tera
