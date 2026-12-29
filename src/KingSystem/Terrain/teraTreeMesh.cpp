#include "KingSystem/Terrain/teraTreeMesh.h"
#include <iterator>

namespace ksys::tera {

namespace {

struct Vertex {
    u8 _0[0x14];
};
KSYS_CHECK_SIZE_NX150(Vertex, 0x14);

const TreeMeshBase::Attribute sAttributes[] = {
    {0x2a, 0x1501, 0, 0, "_p0"},
    {0x25, 0xb01, 8, 1, "_n0"},
    {0x25, 0xb01, 0xc, 2, "_t0"},
    {0x25, 0xb01, 0x10, 8, "_u0"},
};

const TreeMeshBase::Constant sConstants[] = {{11, 0}, {12, 1}};

// These are not used by the tree shaders.
const TreeMeshBase::TextureInfo sTextures[] = {
    {"tera_height", 0},
    {"tera_grass", 1},
    {"tera_normal", 2},
    {"grass_wind_swell", 3},
};

}  // namespace

void TreeMeshBase::m7(void* a1, void* a2) {
    mFlags.set(0x80000000);
    _40 = a1;
    _48 = a2;
}

TreeMesh::~TreeMesh() = default;

void TreeMesh::m39() {}

void TreeMesh::m41() {}

template <s32 Type>
s32 TreeMeshImpl<Type>::calcNumVertices() const {
    return mNumPatches * 10;
}

template <s32 Type>
s32 TreeMeshImpl<Type>::calcNumIndices() const {
    return mNumPatches * 9;
}

template <s32 Type>
s32 TreeMeshImpl<Type>::calcVertexBufferSize() const {
    return mNumVertices * sizeof(Vertex);
}

template <s32 Type>
s32 TreeMeshImpl<Type>::calcIndexBufferSize() const {
    return mNumIndices * sizeof(u32);
}

template <s32 Type>
s32 TreeMeshImpl<Type>::getVertexStride() const {
    return sizeof(Vertex);
}

template <s32 Type>
s32 TreeMeshImpl<Type>::getNumAttributes() const {
    return std::size(sAttributes);
}

template <s32 Type>
u32 TreeMeshImpl<Type>::getAttributeFormat(s32 idx) const {
    return sAttributes[idx].format;
}

template <s32 Type>
u32 TreeMeshImpl<Type>::getAttributeOffset(s32 idx) const {
    return sAttributes[idx].offset;
}

template <s32 Type>
s32 TreeMeshImpl<Type>::getAttributeLocation(s32 idx) const {
    return sAttributes[idx].location;
}

template <s32 Type>
const char* TreeMeshImpl<Type>::getAttributeName(s32 idx) const {
    return sAttributes[idx].name;
}

template <s32 Type>
u32 TreeMeshImpl<Type>::getAttributeType(s32 idx) const {
    return sAttributes[idx].type;
}

template <s32 Type>
s32 TreeMeshImpl<Type>::m19() const {
    return 4;
}

template <s32 Type>
s32 TreeMeshImpl<Type>::getNumConstants() const {
    return std::size(sConstants);
}

template <s32 Type>
s32 TreeMeshImpl<Type>::getConstant0(s32 idx) const {
    return sConstants[idx]._0;
}

template <s32 Type>
s32 TreeMeshImpl<Type>::getConstant4(s32 idx) const {
    return sConstants[idx]._4;
}

template <s32 Type>
s32 TreeMeshImpl<Type>::getNumTextures() const {
    return 0;
}

template <s32 Type>
const char* TreeMeshImpl<Type>::getTextureName(s32 idx) const {
    return sTextures[idx].name;
}

template <s32 Type>
s32 TreeMeshImpl<Type>::getTextureIndex(s32 idx) const {
    return sTextures[idx].index;
}

const char* TreeMesh0::getShaderName() const {
    return "DrawTree0__Tree0";
}

const char* TreeMesh0::getName() const {
    return "Tree0";
}

const char* TreeMesh1::getShaderName() const {
    return "DrawTree1__Tree1";
}

const char* TreeMesh1::getName() const {
    return "Tree1";
}

}  // namespace ksys::tera
