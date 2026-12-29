#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace agl {
class DrawContext;
class IndexStream;
class VertexAttribute;
}  // namespace agl

namespace ksys::tera {

/// Part of a vertex buffer and an index buffer that are shared by several meshes.
class Mesh {
    SEAD_RTTI_BASE(Mesh)
public:
    struct SetUpArg {
        agl::VertexAttribute* vertex_attribute;
        agl::IndexStream* index_stream;
        s32 base_vertex;
        s32 index_offset;
    };

    Mesh();
    virtual ~Mesh();

    // 0x0000007101158c50
    void setUp(const SetUpArg& arg);

    virtual void activateVertexAttribute(agl::DrawContext* context) const;
    /// Draws the entire mesh.
    virtual void draw(agl::DrawContext* context, u32 num_instances) const;
    // 0x00000071012eb4f0
    virtual void draw(agl::DrawContext* context, u32 index_offset, u32 num_indices,
                      u32 num_instances, u32 base_vertex) const;
    virtual void m7(void* a1, void* a2) = 0;
    virtual s32 calcNumVertices() const = 0;
    virtual s32 calcNumIndices() const = 0;

    s32 getNumVertices() const { return mNumVertices; }
    s32 getNumIndices() const { return mNumIndices; }

protected:
    void init_(s32 base_vertex, s32 index_offset);

    agl::VertexAttribute* mVertexAttribute = nullptr;
    agl::IndexStream* mIndexStream = nullptr;
    s32 mBaseInstance = 0;
    s32 mBaseVertex = 0;
    s32 mNumVertices = 0;
    s32 mIndexOffset = 0;
    s32 mNumIndices = 0;
    sead::BitFlag32 mFlags;
};
KSYS_CHECK_SIZE_NX150(Mesh, 0x30);

}  // namespace ksys::tera
