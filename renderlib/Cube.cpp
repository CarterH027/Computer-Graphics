#include "Cube.h"
#include <cmath>

bool Cube::intersect(const ray& r, float tmin, float& tmax, HitRecord& hit) {
    float invX = 1.0f / r.direction().x();
    float invY = 1.0f / r.direction().y();
    float invZ = 1.0f / r.direction().z();


    float tx_min = (minPoint.x() - r.origin().x()) * invX;
    float tx_max = (maxPoint.x() - r.origin().x()) * invX;
    if (invX < 0.0f) std::swap(tx_min, tx_max);

    float ty_min = (minPoint.y() - r.origin().y()) * invY;
    float ty_max = (maxPoint.y() - r.origin().y()) * invY;
    if (invY < 0.0f) std::swap(ty_min, ty_max);

    float t_enter = std::max(tx_min, ty_min);
    float t_leave = std::min(tx_max, ty_max);
    if (t_enter > t_leave) return false;

    float tz_min = (minPoint.z() - r.origin().z()) * invZ;
    float tz_max = (maxPoint.z() - r.origin().z()) * invZ;
    if (invZ < 0.0f) std::swap(tz_min, tz_max);

    t_enter = std::max(t_enter, tz_min);
    t_leave = std::min(t_leave, tz_max);
    if (t_enter > t_leave) return false;

    float t_hit_start = std::max(t_enter, tmin);
    float t_hit_end = std::min(t_leave, tmax);

    if (t_hit_start > t_hit_end) {
        return false;
    }

    if (t_leave < tmin || t_enter > tmax) {return false;}

    float t_hit = (t_enter > tmin) ? t_enter : t_leave;
    if (t_hit <= tmin || t_hit > tmax) {
        return false;
    }

    tmax = t_hit;
    hit.t = t_hit;
    hit.point = r.at(t_hit);
    hit.shape = this;
    hit.shader = shader.get();
    hit.r = r;

    const float eps = 0.001f;
    vec3 outward_normal(0.0f, 0.0f, 0.0f);

    if (std::abs(hit.point.x() - minPoint.x()) < eps) outward_normal = vec3(-1.0f, 0.0f, 0.0f);
    else if (std::abs(hit.point.x() - maxPoint.x()) < eps) outward_normal = vec3(1.0f, 0.0f, 0.0f);
    else if (std::abs(hit.point.y() - minPoint.y()) < eps) outward_normal = vec3(0.0f, -1.0f, 0.0f);
    else if (std::abs(hit.point.y() - maxPoint.y()) < eps) outward_normal = vec3(0.0f, 1.0f, 0.0f);
    else if (std::abs(hit.point.z() - minPoint.z()) < eps) outward_normal = vec3(0.0f, 0.0f, -1.0f);
    else if (std::abs(hit.point.z() - maxPoint.z()) < eps) outward_normal = vec3(0.0f, 0.0f, 1.0f);

    hit.normal = outward_normal;
    hit.set_face_normal(r, outward_normal);
    
    return true;

}

const BoundingBox& Cube::getBox() {
    return bbox;
}