#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <nn/g3d/g3d_ResFile.h>

namespace gsys {

class ModelShaderArchive;

// TODO: incomplete
class ModelResource {
public:
    struct CreateArg {
        explicit CreateArg(void* data);
        void pushBack(ModelShaderArchive* archive);

        void* data;
        sead::FixedPtrArray<ModelShaderArchive, 256> shader_archives;
        bool _818;
        bool _819;
        bool _81a;
        bool _81b;
        bool _81c;
        s32 _820;
        void* _828;
    };

    static ModelResource* create_(const CreateArg& arg, sead::Heap* heap);
    static void destroy(ModelResource* resource);

    nn::g3d::ResFile* getResFile() const { return mResFile; }

private:
    void* _0;
    u8 _8[0x38 - 0x8];
    nn::g3d::ResFile* mResFile;
};

}  // namespace gsys
