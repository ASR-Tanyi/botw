#pragma once

#include <basis/seadTypes.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Terrain/teraMesh.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::tera {

/// Describes how trees are drawn and keeps track of the instances.
// TODO: incomplete
class TreeMeshBase : public Mesh {
    SEAD_RTTI_OVERRIDE(TreeMeshBase, Mesh)
public:
    struct Attribute {
        u32 format;
        u32 type;
        u16 offset;
        s32 location;
        const char* name;
    };

    struct Constant {
        s32 _0;
        s32 _4;
    };

    struct TextureInfo {
        const char* name;
        s32 index;
    };

    // 0x0000007101084b84
    TreeMeshBase(s32 type, s32 a2);

    void m7(void* a1, void* a2) override;

    virtual s32 calcVertexBufferSize() const = 0;
    virtual s32 calcIndexBufferSize() const = 0;
    virtual s32 getVertexStride() const = 0;

    virtual s32 getNumAttributes() const = 0;
    virtual u32 getAttributeFormat(s32 idx) const = 0;
    virtual u32 getAttributeOffset(s32 idx) const = 0;
    virtual s32 getAttributeLocation(s32 idx) const = 0;
    virtual const char* getAttributeName(s32 idx) const = 0;
    virtual u32 getAttributeType(s32 idx) const = 0;

    virtual s32 m19() const = 0;
    virtual s32 getNumConstants() const = 0;
    virtual s32 getConstant0(s32 idx) const = 0;
    virtual s32 getConstant4(s32 idx) const = 0;

    virtual s32 getNumTextures() const = 0;
    virtual const char* getTextureName(s32 idx) const = 0;
    virtual s32 getTextureIndex(s32 idx) const = 0;

    virtual const char* getShaderName() const = 0;
    virtual const char* getName() const = 0;

    virtual s32 getType() const { return mType; }
    virtual s32 get34() const { return _34; }

    virtual bool isFull() const = 0;
    virtual s32 getMaxNumInstances() const = 0;
    virtual s32 getNumInstances() const = 0;

    virtual void m33() = 0;
    virtual void m34() = 0;
    virtual void m35() = 0;
    virtual void m36() = 0;
    virtual void m37() = 0;
    virtual void m38() = 0;
    virtual void m39() {}
    virtual void m40() = 0;
    virtual void m41() {}
    virtual s32 m42() const = 0;
    virtual void m43() = 0;
    virtual void m44() {}
    virtual void m45() {}

protected:
    s32 mType;
    s32 _34;
    s32 _38 = -1;
    s32 _3c = -1;
    void* _40 = nullptr;
    void* _48 = nullptr;
    void* _50 = nullptr;
    s32 _58 = 0;
    s32 _5c = 0;
    s32 mNumPatches = 0;
};
KSYS_CHECK_SIZE_NX150(TreeMeshBase, 0x68);

// TODO: incomplete
class TreeMesh : public TreeMeshBase {
    SEAD_RTTI_OVERRIDE(TreeMesh, TreeMeshBase)
public:
    TreeMesh(s32 type, s32 a2);
    ~TreeMesh() override;

    bool isFull() const override { return mNumInstances >= 2038; }
    s32 getMaxNumInstances() const override { return 2048; }
    s32 getNumInstances() const override { return mNumInstances; }

    // 0x00000071010861a8
    void m33() override;
    // 0x0000007101086590
    void m34() override;
    // 0x00000071010868dc
    void m35() override;
    // 0x0000007101086d60
    void m36() override;
    // 0x0000007101086ee0
    void m37() override;
    // 0x00000071010872c8
    void m38() override;
    void m39() override;
    // 0x0000007101085648
    void m40() override;
    void m41() override;
    s32 m42() const override { return getType(); }
    // 0x0000007101085c4c
    void m43() override;
    void m44() override {}
    void m45() override {}

private:
    sead::CriticalSection mCS;
    u8 _a8[0x30a8 - 0xa8];
    s32 mNumInstances = 0;
};

/// Implements the functions that only depend on constant data.
template <s32 Type>
class TreeMeshImpl : public TreeMesh {
public:
    explicit TreeMeshImpl(s32 a2) : TreeMesh(Type, a2) {}

    s32 calcNumVertices() const override;
    s32 calcNumIndices() const override;
    s32 calcVertexBufferSize() const override;
    s32 calcIndexBufferSize() const override;
    s32 getVertexStride() const override;

    s32 getNumAttributes() const override;
    u32 getAttributeFormat(s32 idx) const override;
    u32 getAttributeOffset(s32 idx) const override;
    s32 getAttributeLocation(s32 idx) const override;
    const char* getAttributeName(s32 idx) const override;
    u32 getAttributeType(s32 idx) const override;

    s32 m19() const override;
    s32 getNumConstants() const override;
    s32 getConstant0(s32 idx) const override;
    s32 getConstant4(s32 idx) const override;

    s32 getNumTextures() const override;
    const char* getTextureName(s32 idx) const override;
    s32 getTextureIndex(s32 idx) const override;
};

class TreeMesh0 : public TreeMeshImpl<0> {
    SEAD_RTTI_OVERRIDE(TreeMesh0, TreeMesh)
public:
    using TreeMeshImpl::TreeMeshImpl;

    const char* getShaderName() const override;
    const char* getName() const override;
};

class TreeMesh1 : public TreeMeshImpl<1> {
    SEAD_RTTI_OVERRIDE(TreeMesh1, TreeMesh)
public:
    using TreeMeshImpl::TreeMeshImpl;

    const char* getShaderName() const override;
    const char* getName() const override;
};

}  // namespace ksys::tera
