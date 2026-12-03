#pragma once

#include "Shader.h"
#include "BlinnPhong.h"
#include "Mirror.h"
#include "color.h"

class ColoredMirror : public Shader {
    public:
    ColoredMirror(): percent_mirror(0.5), phongExp(1.0), specCoefficient(color(1.0,1.0,1.0)), shader_color(color(1.0, 0.2, 0.2)) {}
    ColoredMirror(float pe): percent_mirror(0.5), phongExp(pe), specCoefficient(color(1.0f,1.0f,1.0f)), shader_color(color(1.0f,0.2f,0.2f)) {}
    ColoredMirror(float pe, color sc): percent_mirror(0.5), phongExp(pe), specCoefficient(sc), shader_color(1.0f, 0.2f, 0.2f) {}
    ColoredMirror(float pe, color sc, color col): percent_mirror(0.5), phongExp(pe), specCoefficient(sc), shader_color(col) {}
    ColoredMirror(float pe, color sc, color col, float pct_mirror): percent_mirror(pct_mirror), phongExp(pe), specCoefficient(sc), shader_color(col) {}
    ColoredMirror(float pe, color col, float pct_mirror): percent_mirror(pct_mirror), phongExp(pe), specCoefficient(1.0f,1.0f,1.0f), shader_color(col) {}
    
    color rayColor(HitRecord& h, const std::vector<std::shared_ptr<Light>>& lights, const Scene& scene, int depth) const override;


    private:
    float percent_mirror;
    float phongExp;
    color specCoefficient;
    color shader_color;
    
};