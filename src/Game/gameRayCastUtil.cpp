#include "Game/gameRayCastUtil.h"
#include <cmath>
#include <math/seadMathCalcCommon.h>
#include "Game/gameRayCastHelper.h"

namespace uking {

static bool isSteep(const sead::Vector3f& normal) {
    return sead::Mathf::abs(normal.y) < std::cos(sead::Mathf::deg2rad(50));
}

bool checkGroundStep(const sead::Vector3f& pos, const sead::Vector3f& dir, f32 distance,
                     f32 height) {
    sead::Vector3f end = pos;
    end += dir * distance;

    RayCastHelper ray_cast(ksys::phys::GroundHit::HitAll);
    ray_cast.enableGroundLayers();

    sead::Vector3f ray_pos;
    ray_pos.set(pos);
    ray_pos.y += 0.3f;
    ray_cast.setStart(ray_pos);
    ray_pos.set(end.x, end.y + 0.3f, end.z);
    ray_cast.setEnd(ray_pos);
    ray_cast.cast();
    if (ray_cast.hasHit()) {
        sead::Vector3f normal;
        ray_cast.getHitNormal(&normal);
        return isSteep(normal);
    }

    ray_cast.resetResult();
    ray_cast.setStart(ray_pos);
    ray_pos.y -= height + 1.0f;
    ray_cast.setEnd(ray_pos);
    ray_cast.cast();
    if (!ray_cast.hasHit())
        return true;

    sead::Vector3f hit_pos;
    ray_cast.getHitPosition(&hit_pos);
    if (!(pos.y - hit_pos.y > height))
        return false;

    ray_pos.x = hit_pos.x;
    ray_pos.z = hit_pos.z;
    ray_pos.y = hit_pos.y + 0.1f;
    ray_cast.setStart(ray_pos);
    ray_pos.x = pos.x;
    ray_pos.z = pos.z;
    ray_cast.setEnd(ray_pos);
    ray_cast.cast();
    if (!ray_cast.hasHit())
        return true;

    sead::Vector3f normal;
    ray_cast.getHitNormal(&normal);
    return isSteep(normal);
}

bool rayCastGround(const sead::Vector3f& from, const sead::Vector3f& to, sead::Vector3f* hit_pos,
                   sead::Vector3f* hit_normal, ksys::phys::MaterialMask* hit_material) {
    RayCastHelper ray_cast(ksys::phys::GroundHit::HitAll);
    ray_cast.enableGroundLayers();
    ray_cast.setStart(from);
    ray_cast.setEnd(to);
    ray_cast.cast();
    if (!ray_cast.hasHit())
        return false;

    if (hit_pos)
        ray_cast.getHitPosition(hit_pos);
    if (hit_normal)
        ray_cast.getHitNormal(hit_normal);
    if (hit_material)
        *hit_material = ray_cast.getHitMaterialMask();
    return true;
}

}  // namespace uking
