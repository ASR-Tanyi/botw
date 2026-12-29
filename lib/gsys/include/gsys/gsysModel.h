#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

namespace gsys {

class ModelAnimation;

class IModelAccesssHandle;
struct BoneAccessKey;
struct MaterialAccessKey;
class ModelBone;
class ModelUnit;

class ModelInfo {
public:
    ModelUnit* mModelUnit;
    void* _8;
    void* _10;
    u32 _18;
    s16 mAccessIndex;
    u8 _1e;
    void* _20;
    void* _28;
    u32 _30;
    u32 _34;
};

// TODO
class Model : public sead::IDisposer, public sead::hostio::Node {
public:
    Model();
    ~Model() override;

    sead::PtrArray<ModelInfo>& getUnits() { return mUnitAccess; }
    const sead::PtrArray<ModelInfo>& getUnits() const { return mUnitAccess; }

    const sead::Matrix34f& getMatrix() const { return mMatrix; }
    void setMatrix(const sead::Matrix34f& matrix) {
        _a0.set(1);
        mMatrix = matrix;
    }
    const sead::Vector3f& getScale() const { return _88; }
    void setScale(const sead::Vector3f& scale) {
        _a0.set(1);
        _88 = scale;
    }

    void setBoneLocalMatrix(const BoneAccessKey& key, const sead::Matrix34f& matrix,
                            const sead::Vector3f& scale);

    BoneAccessKey searchBone(const sead::SafeString& bone_name) const;

    void destroyAnimation();
    MaterialAccessKey searchMaterial(const sead::SafeString& material_name) const;
    int countBoneNum() const;
    void setXluZPrePassID(u32 id);
    void applyAnimationTo(Model* model, u32 flags);
    ModelAnimation* getAnimation() const { return mAnimation; }

    bool isVisible(int view_idx) const;
    void updateWorldMatrix();
    // TODO: figure out the name
    void x(bool a, bool b);

    // For internal use.
    void add_(IModelAccesssHandle* handle) const;
    void remove_(IModelAccesssHandle* handle) const;
    sead::CriticalSection& getCS() const { return mCS; }

private:
    sead::Buffer<ModelInfo> mUnitPool;
    /// Indices into this array are called "model unit access indices".
    sead::PtrArray<ModelInfo> mUnitAccess;
    sead::PtrArray<ModelInfo> _48;
    sead::Matrix34f mMatrix = sead::Matrix34f::ident;
    sead::Vector3f _88 = sead::Vector3f::ones;
    sead::Vector3f _94 = sead::Vector3f::ones;
    sead::BitFlag8 _a0 = 1;
    bool _a1 = false;
    bool _a2 = true;
    bool _a3 = false;
    u16 mNumModels = 0;
    u8 _a6[0xd0 - 0xa6];
    ModelAnimation* mAnimation;
    u8 _d8[0x140 - 0xd8];
    mutable sead::CriticalSection mCS;
    sead::OffsetList<IModelAccesssHandle> mHandleList;
    sead::FixedSafeString<256> mName{"名称未設定"};
    u8 _2b0[0x2b8 - 0x2b0];
};

}  // namespace gsys
