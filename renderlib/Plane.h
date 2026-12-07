#pragma once

#include "hittable.h"
#include "Shape.h"
#include "NormalShader.h"
#include "BoundingBox.h"

#include <cmath>

class Plane : public Shape {
    
    public:
    Plane(): corner(point3(-5.0f, -1.0f, -5.0f)), edge1(10.0f, 0.0f, 0.0f), edge2(0.0f, 0.0f, 10.0f), shader(std::make_shared<NormalShader>()) {
        vec3 n  = cross(edge1, edge2);
        normal = unit_vector(n);
        D = dot(normal, corner);
        w = n / dot(n, n);
        computeBox();
    }
    Plane(point3 corner, vec3 edge1, vec3 edge2, std::shared_ptr<Shader> shader): corner(corner), edge1(edge1), edge2(edge2), shader(shader) {
        vec3 n  = cross(edge1, edge2);
        normal = unit_vector(n);
        D = dot(normal, corner);
        w = n / dot(n, n);
        computeBox();
    }

    bool intersect(const ray& r, float tmin, float& tmax, HitRecord& hit) override;
    const BoundingBox& getBox() override;


    vec3 centroid() {
        return corner + 0.5f * edge1 + 0.5f * edge2;
    }

    private:
    void computeBox() {
        vec3 p0 = corner;
        vec3 p1 = corner + edge1;
        vec3 p2 = corner + edge2;
        vec3 p3 = corner + edge1 + edge2;

        float xmin = std::min({p0.x(), p1.x(), p2.x(), p3.x()});
        float xmax = std::max({p0.x(), p1.x(), p2.x(), p3.x()});

        float ymin = std::min({p0.y(), p1.y(), p2.y(), p3.y()});
        float ymax = std::max({p0.y(), p1.y(), p2.y(), p3.y()});

        float zmin = std::min({p0.z(), p1.z(), p2.z(), p3.z()});
        float zmax = std::max({p0.z(), p1.z(), p2.z(), p3.z()});

        const float delta = 0.0001f;
        if (xmax - xmin < delta) { xmin -= delta; xmax += delta; }
        if (ymax - ymin < delta) { ymin -= delta; ymax += delta; }
        if (zmax - zmin < delta) { zmin -= delta; zmax += delta; }

        bbox = BoundingBox(xmin, xmax, ymin, ymax, zmin, zmax);
    }

    std::shared_ptr<Shader> shader;
    point3 corner;
    vec3 edge1; 
    vec3 edge2;
    vec3 w;
    vec3 normal;
    float D;
    BoundingBox bbox;
};