#include "Dielectric.h"


color Dielectric::rayColor(HitRecord& hit, const std::vector<std::shared_ptr<Light>>& lights, const Scene& scene, int depth) const {
    
    double ri = hit.front_face ? (1.0/refraction_index) : refraction_index;

    vec3 unit_direction = unit_vector(hit.r.direction());
    double cos_theta = std::fmin(dot(-unit_direction, hit.normal), 1.0);
    double sin_theta = std::sqrt(1.0 - cos_theta*cos_theta);

    bool cannot_refract = ri * sin_theta > 1.0;
    vec3 direction;

    if (cannot_refract || reflectance(cos_theta, ri) > random_double()) { 
        double dir_x = unit_direction.x() - 2 * dot(unit_direction, hit.normal);
        double dir_y = unit_direction.y() - 2 * dot(unit_direction, hit.normal);
        double dir_z = unit_direction.z() - 2 * dot(unit_direction, hit.normal);
        direction = vec3(dir_x, dir_y, dir_z);
    } else {
        vec3 r_out_perp = ri * (unit_direction + cos_theta * hit.normal);
        vec3 r_out_parallel = -std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())) * hit.normal;
        direction = r_out_perp + r_out_parallel;
    }

    ray refraction_ray = ray(hit.point, direction);

    color refracted_color = scene.computeRayColor(refraction_ray, 0.001, inf, depth - 1) * attenuation;

    return refracted_color;
}