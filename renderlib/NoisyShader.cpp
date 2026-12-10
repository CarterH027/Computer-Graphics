#include "NoisyShader.h"

color NoisyShader::rayColor(HitRecord& hit, const std::vector<std::shared_ptr<Light>>& lights, const Scene& scene, int depth) const {
    noise.applyNoise(hit, scale, strength, H, octaves);
    return base_shader->rayColor(hit, lights, scene, depth);
}