#pragma once 

#include "Shader.h"
#include "Perlin.h"

class NoisyShader : public Shader{
    public:
    NoisyShader(std::shared_ptr<Shader> base_shader, const PerlinNoise& noise, double scale, double strength, float H, int octaves) :
                base_shader(base_shader), noise(noise), scale(scale), strength(strength), H(H), octaves(octaves) {}


    color rayColor(HitRecord& h, const std::vector<std::shared_ptr<Light>>& lights, const Scene& scene, int depth) const override;

    private:
    std::shared_ptr<Shader> base_shader;
    PerlinNoise noise;
    double scale, strength;
    float H;
    int octaves;
};