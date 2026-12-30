#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::chm {
class ElementInstance;
}

namespace ksys::tera {

// TODO:
class ApertureMaps {
    void updateMap();
};
class ApertureMapsCollector {
    void allocateImage();
    void releaseImage();
};
class Core {
public:
    class Grass {
    public:
        /// Handles the effects of chemical elements (other than spreading fire).
        class ElementMgr {
        public:
            // 0x0000007101065104
            void applyElement(const chm::ElementInstance* element);
        };

        ElementMgr* getElementMgr() const { return mElementMgr; }

        /// @return 0 if there is no grass data at the specified position.
        s32 calcHeight(f32* height, const sead::Vector2f& pos) const;
        // 0x00000071011501c0
        void calcFire();
        // 0x00000071011501c8
        void clearFire();
        // 0x00000071011501d0
        void updateFire();

    private:
        u8 _0[0x28];
        ElementMgr* mElementMgr;
    };
    class Model;
    class Tree;
};
class ImageResourceMgr {
    void procUnloadResidualRequest();
};
class ResourceHolder;
class Scene {
public:
    void allocateApertureMapsCollectorImage(sead::Heap* heap);

    s32 getMaterial(u8 idx) const { return mMaterials[idx].material; }

private:
    void exportFileBinary();

    struct Material {
        s32 material;
        u8 _4[0x14];
    };
    KSYS_CHECK_SIZE_NX150(Material, 0x18);

    u8 _0[0xe8];
    // FIXME: size
    Material mMaterials[1];
};
class System {
    // FIXME: these are probably members of a base class.
    u8 _0[0x300];

    SEAD_SINGLETON_DISPOSER(System)
    System();
    ~System();

public:
    void loadScene();

    // TODO: name. Set when the system can be queried?
    bool checkFlag2() const { return mFlags & 2; }
    Core::Grass* getGrass() const;

private:
    u8 _320[0xa50 - 0x320];
    void* _a50;
    u32 mFlags;
};
KSYS_CHECK_SIZE_NX150(System, 0xa60);
class Water {
    void setUpAttributeTable();
};

struct MaterialIndices {
    u8 _0 = 0xff;
    s8 _1 = 0;
    u8 _2 = 0;
    u8 _3 = 0;

    u8 getMainIndex() const { return _1 >= 0 ? _3 : _2; }
};

/// @return 0 if there is no terrain at the specified position.
s32 calcTerrainHeight(f32* height, const sead::Vector2f& pos, const Scene* scene, s32 level = -1,
                      s32 a5 = 0);
s32 calcWaterHeight(f32* height, const sead::Vector2f& pos, const Scene* scene);
s32 calcMaterialIndices(MaterialIndices* indices, const sead::Vector2f& pos, const Scene* scene,
                        bool a4);

Scene* getScene();
bool checkTeraSystemStatus();

}  // namespace ksys::tera
