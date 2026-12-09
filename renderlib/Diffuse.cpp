#include "Diffuse.h"

color Diffuse::rayColor(HitRecord& hit, const std::vector<std::shared_ptr<Light>>& lights, const Scene& scene, int depth) const {

    //color directLight(0.0, 0.0, 0.0);
    //for (const auto& light : lights) {
    //    double nDotL = std::max(0.0, dot(hit.normal, light->direction(hit.point)));
    //    directLight += shaderColor * light->getColor() * nDotL;
    //}
    auto scatterDirection = hit.normal + random_unit_vector();

    if (scatterDirection.nearZero()) {
        scatterDirection = hit.normal;
    }

    vec3 scatterOrigin = hit.point + (hit.normal * 0.001f);
    ray scatteredRay(scatterOrigin, scatterDirection);
    
    color scatteredColor = scene.computeRayColor(scatteredRay, 0.001, inf, depth - 1) * shaderColor;

    return scatteredColor;
}