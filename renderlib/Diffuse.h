#pragma once

#include "Shader.h"
#include "color.h"
#include "Scene.h"

#include <algorithm>

class Diffuse : public Shader {
    public:
    Diffuse() : shaderColor(color(1.0, 0.2, 0.2)) {}
    Diffuse(color col) : shaderColor(col) {}

    color rayColor(HitRecord& h, const std::vector<std::shared_ptr<Light>>& lights, const Scene& scene, int depth) const override;

    private:
    color shaderColor;
    color attenuation;
    float inf = std::numeric_limits<float>::max();

};
