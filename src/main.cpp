#include <memory>
#include "math/vector.h"
#include "geometry/sphere.h"
#include "geometry/plane.h"
#include "geometry/triangle.h"
#include "scene/scene.h"
#include "render/camera.h"
#include "render/image.h"
#include "io/jpeg_saver.h"
#include "material/lambert_shader.h"
#include "light/light.h"

int main() {
    // Position and configure the camera
    Camera camera(Vector(0, 0, -1), 2.0);

    // Materials are declared before the scene: shapes only point to them,
    // so they must outlive the scene (locals are destroyed in reverse order)
    LambertShader ballMaterial(Colour(1.0, 0.0, 0.0));
    LambertShader floorMaterial(Colour(0.8, 0.8, 0.8));
    LambertShader triangleMaterial(Colour(0.1, 0.4, 1.0));

    // Describe the scene: a red ball resting on a grey floor, lit from the top left,
    // with a blue triangle standing on the floor to its right
    Scene scene(Light(Vector(-10, 10, -5), Colour(1.0, 1.0, 1.0)));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, &ballMaterial));
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), &floorMaterial));

    // Base on the floor, top leaning back. The corners are given in the order
    // that makes the normal point towards the camera and the light.
    scene.add(std::make_unique<Triangle>(Vector(3, -5, 5), Vector(4.6, -1, 6), Vector(5.4, -5, 5), &triangleMaterial));

    // Setup memory buffer for final image
    const int imageWidth = 512;
    const int imageHeight = 512;
    Image image(imageWidth, imageHeight);

    // Render the scene into the image
    camera.render(scene, image);

    // Save the rendered image to a file
    JpegSaver saver;
    saver.save(image, "image.jpg");

    return 0;
}
