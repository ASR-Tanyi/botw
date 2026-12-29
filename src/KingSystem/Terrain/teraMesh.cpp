#include "KingSystem/Terrain/teraMesh.h"

namespace agl {
// TODO: move this to agl.
class VertexAttribute {
public:
    void activate(DrawContext* context) const;
};
}  // namespace agl

namespace ksys::tera {

// NON_MATCHING: the members are not cleared with memset-like stores
Mesh::Mesh() {
    mFlags.set(1);
}

Mesh::~Mesh() = default;

void Mesh::init_(s32 base_vertex, s32 index_offset) {
    mBaseVertex = base_vertex;
    mNumVertices = calcNumVertices();
    mIndexOffset = index_offset;
    mNumIndices = calcNumIndices();
    mFlags.set(0x40000000);
}

void Mesh::activateVertexAttribute(agl::DrawContext* context) const {
    mVertexAttribute->activate(context);
}

void Mesh::draw(agl::DrawContext* context, u32 num_instances) const {
    draw(context, 0, mNumIndices, num_instances, 0);
}

}  // namespace ksys::tera
