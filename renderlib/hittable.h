#pragma once

#include "ray.h"
#include "vec3.h"

class Shader;
class Shape; 

struct HitRecord {
    ray r;
    point3 point;
    vec3 normal;
    double t;
    const Shape* shape = nullptr;
    const Shader* shader = nullptr;

    bool front_face;

    void set_face_normal(const ray& r, const vec3& outward_normal) {
        front_face = dot(r.direction(), outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
}; 

