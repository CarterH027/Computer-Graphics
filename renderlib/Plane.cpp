#include "Plane.h"

bool Plane::intersect(const ray& r, float tmin, float& tmax, HitRecord& hit) {
    float denom = dot(normal, r.direction());

    if (std::abs(denom) < 0.0001) {
        return false;
    }

    float t = (D - dot(normal, r.origin())) / denom;
    if (t <= tmin || t>= tmax) {
        return false;
    }

    vec3 intersection_pt = r.at(t);
    vec3 planarHit_pt = intersection_pt - corner;
    float alpha = dot(w, cross(planarHit_pt, edge2));
    float beta = dot(w, cross(edge1, planarHit_pt));

    if (alpha < 0.0f || alpha > 1.0f || beta < 0.0f || beta > 1.0f) {
        return false;
    }

    tmax = t;
    hit.t = t;
    hit.point = intersection_pt;
    hit.shape = this;
    hit.shader = shader.get();
    hit.r = r;
    hit.normal = normal;
    hit.set_face_normal(r, normal);

    return true;
}

const BoundingBox& Plane::getBox() {
    return bbox;
}