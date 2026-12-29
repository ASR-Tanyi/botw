#pragma once

#include <container/seadListImpl.h>
#include <prim/seadBitUtil.h>
#include <prim/seadSafeString.h>

namespace gsys {

class Model;

// sic: this should be called IModelAccessHandle
class IModelAccesssHandle {
public:
    IModelAccesssHandle();
    virtual ~IModelAccesssHandle();

    bool search(const Model* p_model, const sead::SafeString& name);
    bool search();
    void remove();

    static constexpr size_t getListNodeOffset() { return offsetof(IModelAccesssHandle, mListNode); }

protected:
    virtual bool searchImpl_() = 0;
    virtual void removeImpl_() = 0;

    sead::SafeString mName = sead::SafeString::cEmptyString;
    const Model* mModel{};
    sead::ListNode mListNode;
};

struct MaterialAccessKey {
    MaterialAccessKey() = default;

    bool isValid() const { return model_unit_index != -1 && material_index != -1; }

    s16 model_unit_index = -1;
    s16 material_index = -1;
};

struct BoneAccessKey {
    BoneAccessKey() { reset(); }
    BoneAccessKey(int model_unit_index_, int bone_index_)
        : model_unit_index(model_unit_index_), bone_index(bone_index_) {}

    void reset() {
        model_unit_index = -1;
        bone_index = -1;
    }

    bool isValid() const { return model_unit_index != -1 && bone_index != -1; }

    friend bool operator==(const BoneAccessKey& lhs, const BoneAccessKey& rhs) {
        static_assert(sizeof(BoneAccessKey) == sizeof(u32));
        return sead::BitUtil::bitCastPtr<u32>(&lhs) == sead::BitUtil::bitCastPtr<u32>(&rhs);
    }

    friend bool operator!=(const BoneAccessKey& lhs, const BoneAccessKey& rhs) {
        return !operator==(lhs, rhs);
    }

    s16 model_unit_index{};
    s16 bone_index{};
};

class BoneAccessKeyEx : public IModelAccesssHandle {
public:
    BoneAccessKeyEx();
    ~BoneAccessKeyEx() override;

    using IModelAccesssHandle::search;
    bool search(const Model* p_model, const BoneAccessKey& key);

    bool isValid() const { return mKey.isValid(); }

    BoneAccessKey& getKey() { return mKey; }
    const BoneAccessKey& getKey() const { return mKey; }

protected:
    bool searchImpl_() override;
    void removeImpl_() override;

    BoneAccessKey mKey;
};

}  // namespace gsys
