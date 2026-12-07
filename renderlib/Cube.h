#pragma once

#include "hittable.h"
#include "Shape.h"
#include "NormalShader.h"
#include "BoundingBox.h"

class Cube : public Shape {

    public:
    Cube():  minPoint(vec3(-1.0f, -1.0f, -3.0f)), maxPoint(vec3(1.0f, 1.0f, -1.0f)), shader(std::make_shared<NormalShader>()) {computeBox();}
    Cube(vec3 minPoint, vec3 maxPoint): minPoint(minPoint), maxPoint(maxPoint), shader(std::make_shared<NormalShader>()) {computeBox();}
    Cube(vec3 minPoint, vec3 maxPoint, std::shared_ptr<Shader> shader): minPoint(minPoint), maxPoint(maxPoint), shader(shader) {computeBox();}
    
    bool intersect(const ray& r, float tmin, float& tmax, HitRecord& hit) override;
    const BoundingBox& getBox() override;
     
    vec3 centroid() {
        return vec3((minPoint.x() + maxPoint.x())/2, (minPoint.y() + maxPoint.y())/2, (minPoint.z() + maxPoint.z())/2);
    }


    private:
    void computeBox() {
        point3 min_corner = minPoint;
        point3 max_corner = maxPoint;
        bbox = BoundingBox(min_corner.x(), max_corner.x(), min_corner.y(), max_corner.y(), max_corner.z(), min_corner.z());
    }

    vec3 minPoint;
    vec3 maxPoint;
    std::shared_ptr<Shader> shader;
    BoundingBox bbox;
};

