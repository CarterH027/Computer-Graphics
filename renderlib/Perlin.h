#pragma once

#include "vec3.h"
#include "hittable.h"

#include <vector>
#include <numeric>
#include <random>
#include <algorithm>
#include <cmath>

class PerlinNoise {

    public:
    
    // Instantiate and populate the array of integers
    PerlinNoise(unsigned int seed = 0) {
        p.resize(256);
        std::iota(p.begin(), p.end(), 0);
        std::default_random_engine engine(seed);
        std::shuffle(p.begin(), p.end(), engine);

        p.reserve(512);
        for (int i = 0; i < 256; ++i) {
            p.push_back(p[i]);
        }
    }

    double noise(double x, double y, double z) const {
        //finds the bottom left coorner of the unit cube the contains the vector
        int X = static_cast<int>(std::floor(x)) & 255;
        int Y = static_cast<int>(std::floor(y)) & 255;
        int Z = static_cast<int>(std::floor(z)) & 255;

        //map everything into [0,1] space
        x -= std::floor(x);
        y -= std::floor(y);
        z -= std::floor(z);

        //weights for lerp
        double u = fade(x);
        double v = fade(y);
        double w = fade(z);

        //each face of the unit cube
        int A = p[X] + Y;
        int AA = p[A] + Z;
        int AB = p[A + 1] + Z;
        int B = p[X + 1] + Y;
        int BA = p[B] + Z;
        int BB = p[B + 1] + Z; 

    
        return lerp(w,              //lerp front and back faces
            lerp(v,                 //lerp top and bottom faces
                lerp(u, grad(p[AA], x, y, z),       //lerp left and right faces
                      grad(p[BA], x -1.0, y, z)),
                lerp(u, grad(p[AB], x, y-1.0, z),
                       grad(p[BB], x-1.0, y-1.0, z))),
            lerp(v,                 //lerp top and bottom faces
                lerp(u, grad(p[AA + 1], x, y, z-1.0), //lerp left and right faces
                        grad(p[BA + 1], x - 1.0, y, z - 1.0)),
                lerp(u, grad(p[AB + 1], x , y - 1.0, z - 1.0),
                        grad(p[BB + 1], x - 1.0, y - 1.0, z - 1.0)))                
                );
    }

    //Brownian Motion constructed with help from https://iquilezles.org/articles/fbm/
    double fractalBrownianMotion(vec3 vector, float hurstExp, int numOctaves) const {
        double G = std::pow(2, -hurstExp);
        double frequency = 1.0;
        double amplitude = 1.0;
        double total = 0.0;
        //double the frequency for each pass, and multiply the amplitude by the value of G where G = Gain
        //this will shrink the amplitude and create smaller details on top of the main shape from our perlin noise
        for(int i = 0; i < numOctaves; i++) {
            total += amplitude * noise((vector.x() * frequency), (vector.y() * frequency), (vector.z() * frequency));
            frequency *= 2.0;
            amplitude *= G;
        }
        return total;
    }

    // A function to apply the noise to the hit record variables
    void applyNoise(HitRecord& hit, double scale, double strength, double H, int octaves) const {
        double eps = 0.001;
        vec3 scaledPoint = hit.point * scale;

        double dx = fractalBrownianMotion(hit.point + vec3(eps, 0, 0), H, octaves) - fractalBrownianMotion(hit.point - vec3(eps, 0, 0), H, octaves);
        double dy = fractalBrownianMotion(hit.point + vec3(0, eps, 0), H, octaves) - fractalBrownianMotion(hit.point - vec3(0, eps, 0), H, octaves);
        double dz = fractalBrownianMotion(hit.point + vec3(0, 0, eps), H, octaves) - fractalBrownianMotion(hit.point - vec3(0, 0, eps), H, octaves);

        vec3 gradient = vec3(dx, dy, dz) / (2.0 * eps);

        vec3 surfaceGradient = gradient - hit.normal * dot(gradient, hit.normal);
        vec3 alteredNormal = unit_vector(hit.normal - surfaceGradient * strength);

        double height = fractalBrownianMotion(scaledPoint, H, octaves);
        
        hit.point += hit.normal * (height * strength);
        hit.normal = alteredNormal;
    }

    private:
    // vector of 256 random ints as described in Perlin's improved noise function
    std::vector<int> p;

    double fade(double t) const {
        // 6t^5 - 15t^4 + 10t^3
        return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
    }

    double lerp(double t, double a, double b) const {
        return a + t * (b - a);
    }

    // bitwise grad() function from Perlin's improved noise
    double grad(int hash, double x, double y, double z) const {
        /* 
        honestly the logic of this function is way over my head.
        To my understanding, though, it uses some bitwise functions to 
        hide the math of creating an array of 3d unit vectors
        to get the same effect for much cheaper. This should also make look-up
        much faster in-turn.
        */
        int h = hash & 15;
        double u = h < 8 ? x : y;
        double v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
        return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
    }


};