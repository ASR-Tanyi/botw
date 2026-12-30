/**
 * @file ui2d_GraphicsResource.h
 * @brief Resources that are shared by all layouts.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_Sampler.h>

namespace nn::ui2d {

class GraphicsResource {
public:
    using RegisterSamplerSlot = bool (*)(gfx::DescriptorSlot* slot,
                                         const gfx::TSampler<gfx::DefaultApi>& sampler,
                                         void* user_data);
    using UnregisterSamplerSlot = void (*)(gfx::DescriptorSlot* slot,
                                           const gfx::TSampler<gfx::DefaultApi>& sampler,
                                           void* user_data);

    GraphicsResource();
    ~GraphicsResource();

    void Setup(gfx::Device* device, s32 char_num_max);
    void Finalize(gfx::Device* device);

    void RegisterCommonSamplerSlot(RegisterSamplerSlot callback, void* user_data);
    void UnregisterCommonSamplerSlot(UnregisterSamplerSlot callback, void* user_data);

private:
    alignas(8) u8 _0[0xab8];
};

}  // namespace nn::ui2d
