#pragma once 

#include "Shape.h"
#include "Shader.h"
#include "Scene.h"

#include <cstdlib>
#include <cmath>


//random_double = std::rand() / (RAND_MAX + 1.0);
class Dielectric : public Shader { 
    public:
    // default to ~glass refraction index
    Dielectric() : refraction_index(1.5), attenuation(1.0f, 1.0f, 1.0f) {}
    Dielectric(double refraction_index) : refraction_index(refraction_index), attenuation(1.0f, 1.0f, 1.0f) {}
    Dielectric(double refraction_index, color attenuation): refraction_index(refraction_index), attenuation(attenuation) {}

    color rayColor(HitRecord& h, const std::vector<std::shared_ptr<Light>>& lights, const Scene& scene, int depth) const override;

    private:
    double refraction_index;
    color attenuation;
    float inf = std::numeric_limits<float>::max();


    static double random_double() { 
        return std::rand() / (RAND_MAX + 1.0);
    }

    static double reflectance(double cosine, double refraction_index) { 
        auto r0 = (1 - refraction_index) / (1 + refraction_index);
        r0 = r0*r0;
        return r0 + (1-r0) * std::pow((1 - cosine),5);
    }
}; 