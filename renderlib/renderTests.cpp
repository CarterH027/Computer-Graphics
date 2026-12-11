#include "vec3.h"
#include "Framebuffer.h"
#include "PerspectiveCamera.h"
#include "ray.h"
#include "hittable.h"
#include "Sphere.h"
#include "Triangle.h"
#include "Shape.h"
#include "Scene.h"
#include "Shader.h"
#include "Lambertian.h"
#include "BlinnPhong.h"
#include "Light.h"
#include "PointLight.h"
#include "Functions.h"
#include "Mirror.h"
#include "ColoredMirror.h"
#include "Dielectric.h"
#include "Cube.h"
#include "Plane.h"
#include "Diffuse.h"
#include "NoisyShader.h"

#include <memory>
#include <limits>
#include <vector>
#include <iostream>

int main(int argc, char** argv) {

    int fb_height = 750;
    int fb_width = 750;
    point3 cam_origin = point3(0.0, 2.0, 0.0);
    vec3 cam_viewdir = vec3(0.0, -0.3, -1.0);
    double camera_focalLength = 1.0;
    double imagePlane_width = 1;
    double imagePlane_height = 1;
    Framebuffer fb = Framebuffer(fb_height, fb_width);
    std::shared_ptr<Camera> cam = std::make_shared<PerspectiveCamera>(cam_origin, cam_viewdir, camera_focalLength, imagePlane_width, imagePlane_height);

    int depth = 4;
    int rpp_Nsquare = 4;


    Scene scene;


    std::string scene_num = argv[1];
    std::string file_name;

    // First scene, simple colored mirror sphere and cube and triangle
    if (scene_num == "1") {
        //scene textures
        auto redMirror = std::make_shared<ColoredMirror>(32, color(1.0, 0.2, 0.2), 0.1);
        auto floor = std::make_shared<Lambertian>(color(0.25, 0.25, 0.25));
        auto blueMirror = std::make_shared<ColoredMirror>(128, color(0.2f, 0.2f, 1.0f), 0.1);
        auto greenMirror = std::make_shared<ColoredMirror>(64, color(0.2f, 1.0f, 0.2f), 0.1);

        // --- Shapes --- //
        scene.addShape(
            std::make_shared<Sphere>(
                vec3(0.0f, 0.5f, -7.0f), 1, redMirror
            )
        );
        
        scene.addShape(
            std::make_shared<Triangle>(
                vec3(-2.5f, 0.0f, -5.5f), vec3(-1.0f, 0.0f, -5.5f), vec3(-1.75f, 1.5f, -5.5f), blueMirror 
            )
        );

        scene.addShape(
            std::make_shared<Cube>(
                vec3(1.0f, 0.0f, -10.5f), vec3(3.0f, 2.0f, -8.5f), greenMirror
            )
        );

        scene.addShape(
            std::make_shared<Plane>(
                vec3(-20.0f, -1.0f, 10.0f), vec3(40.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, -40.0f), floor
            )
        );


        // --- Lights --- //
        scene.addLight(
            std::make_shared<PointLight>(vec3(0.0, 4.0, 0), color(0.85, 0.85, 0.85))
        );

        //scene initialization (AFTER SHAPES, LIGHTS, TEXTURES)
        scene.buildBVH();

        file_name = "renderTest_1.png";
    }

    // |=========================================================|

    // Second scene: Dielectric sphere with 'glass' property
    if (scene_num == "2") {
        //scene textures
        auto glass = std::make_shared<Dielectric>();
        auto floor = std::make_shared<Diffuse>(color(0.75, 0.75, 0.75));
        auto greenMirror = std::make_shared<ColoredMirror>(64, color(0.2f, 1.0f, 0.2f), 0.1);

        // --- Shapes --- //
        scene.addShape(
            std::make_shared<Sphere>(
                vec3(0.0f, 0.5f, -7.0f), 1, glass
            )
        );
        
        scene.addShape(
            std::make_shared<Plane>(
                vec3(-20.0f, -1.0f, 10.0f), vec3(40.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, -40.0f), floor
            )
        );

        // --- Lights --- //
        scene.addLight(
            std::make_shared<PointLight>(vec3(-3.0f, 5.0f, -6.0f), color(0.85, 0.85, 0.85))
        );

        scene.addLight(
            std::make_shared<PointLight>(vec3(3.5f, 4.0f, -5.75f), color (0.5, 0.8, 0.2))
        );

        scene.buildBVH();

        rpp_Nsquare = 8;

        file_name = "renderTest_2.png";
    }

    // |======================================================|

    // Glass sphere with more shapes
    if (scene_num == "3") {
        auto glass = std::make_shared<Dielectric>();
        auto floor = std::make_shared<Diffuse>(color(0.25, 0.25, 0.25));
        auto redDiff = std::make_shared<Diffuse>(color(1.0, 0.2, 0.2));
        auto blueDiff = std::make_shared<Diffuse>(color(0.2, 0.2, 1.0));
        auto greenDiff = std::make_shared<Diffuse>(color(0.2, 1.0, 0.2));


        scene.addShape(
            std::make_shared<Plane>(
                vec3(-20.0f, -1.0f, 10.0f), vec3(40.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, -40.0f), floor
            )
        );

        scene.addShape(
            std::make_shared<Sphere>(
                vec3(0.0f, 0.5f, -7.0f), 1, glass
            )
        );

        scene.addShape(
            std::make_shared<Sphere>(
                vec3(-1.5f, -0.5f, -5.0f), 0.5, redDiff
            )
        );

        scene.addShape(
            std::make_shared<Sphere>(
                vec3(2.0f, 0.0f, -7.75f), 0.75, blueDiff
            )
        );

        scene.addShape(
            std::make_shared<Sphere>(
                vec3(0.5f, 2.5f, -6.0f), 1.25, greenDiff
            )
        );

        scene.addShape(
            std::make_shared<Cube>(
                vec3(1.0f, 0.0f, -10.5f), vec3(3.0f, 2.0f, -8.5f), redDiff
            )
        );

        scene.addShape(
            std::make_shared<Cube>(
                vec3(-2.0f, 2.0f, -9.5f), vec3(-1.0f, 3.0f, -8.5f), blueDiff
            )
        );
         
        scene.addShape(
            std::make_shared<Cube>(
                vec3(-3.5f, 5.0f, -1.5f), vec3(-3.0f, 5.5f, -0.5f), greenDiff
            )
        );

        scene.buildBVH();

        rpp_Nsquare = 10;

        file_name = "renderTest_3.png";
    }

    if (scene_num == "4") {
        PerlinNoise noise(4);

        auto waterBase = std::make_shared<Dielectric>(1.33, color(0.87, 0.95, 0.99));
        auto water = std::make_shared<NoisyShader>(waterBase, noise, 1.5, 0.004, 1, 4);
        auto floor = std::make_shared<Diffuse>(color(0.48, 0.43, 0.365));
        auto blueDiff = std::make_shared<Diffuse>(color(0.2, 0.2, 1.0));

        scene.addShape(
            std::make_shared<Plane>(
                vec3(-20.0f, -3.0f, 10.0f), vec3(40.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, -40.0f), floor
            )
        );

        scene.addShape(
            std::make_shared<Plane>(
                vec3(-20.0f, -1.0f, 10.0f), vec3(40.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, -40.0f), water
            )
        );

        scene.addShape(
            std::make_shared<Sphere>(
                vec3(2.0f, 0.0f, -7.75f), 0.75, blueDiff
            )
        );

        scene.buildBVH();

        rpp_Nsquare = 8;

        file_name = "renderTest_4.png";
    }




    //end of variables to play with

    float inf = std::numeric_limits<float>::max();
        
     for (int x = 0; x < fb_width; ++x){
        for(int y = 0; y < fb_height; ++y){
            color c = color(0.0,0.0,0.0);
            for(int i = 0; i<rpp_Nsquare; ++i){
                for (int j = 0; j<rpp_Nsquare; ++j){
                    ray r;

                    float iOffset = (i + randomOffset())/rpp_Nsquare;
                    float jOffset = (j + randomOffset())/rpp_Nsquare;

                    cam->generateRay(x + iOffset, y + jOffset, r, fb_height, fb_width);
                    c += scene.computeRayColor(r, 1.0, inf, depth);
                }
            }

            c = c / (rpp_Nsquare*rpp_Nsquare);

            fb.setPixelColor(x, y ,c);
            
        }
    }

    fb.exportToPNG(file_name);

    std::cout << "Successfully output rendered png to " << file_name << std::endl;
    
    return 0;
}