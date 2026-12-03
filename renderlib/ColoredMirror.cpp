#include "ColoredMirror.h"

color ColoredMirror::rayColor(HitRecord& hit, const std::vector<std::shared_ptr<Light>>& lights, const Scene& scene, int depth) const {

    color mirrorComponent = Mirror().rayColor(hit, lights, scene, depth);
    color phongComponent = BlinnPhong(phongExp, specCoefficient, shader_color).rayColor(hit, lights, scene, depth);
    
    color finalColor = (percent_mirror * mirrorComponent) + ((1 - percent_mirror) * phongComponent);

    return finalColor;
}