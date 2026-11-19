#include "raycast.h"

int main(int argc, char *argv[])
{
    // parse arguments
    if (argc != 5)
    {
        printf("Error, usage: raycast width height input.scene output.ppm\n");

        return 1;
    }

    int imgWidth = atoi(argv[1]);
    int imgHeight = atoi(argv[2]);

    assert(imgWidth > 0 && imgHeight > 0);

    uint8_t *pixmap = (uint8_t *)malloc(imgWidth * imgHeight * CHANNELS * sizeof(uint8_t));
    ppmMetadata pixmapMetadata;

    pixmapMetadata.width = imgWidth;
    pixmapMetadata.height = imgHeight;

    float ro[3] = SCENE_ORIGIN;

    Scene *scene = new Scene();
    
    // parse scene file
    parseScene(argv[3], scene);

    // TODO
    BVH *bvhTree = new BVH(&scene->vertices, scene->triangles);
    bvhTree->printTree();

    float viewWidth = scene->viewWidth;
    float viewHeight = scene->viewHeight;
    struct timeval start,end;
    double elapsed;

    // Start timer
    gettimeofday(&start, NULL);

    renderImage(
        imgWidth,
        imgHeight,
        viewWidth,
        viewHeight,
        ro,
        scene,
        bvhTree,
        pixmap);
        
    // End timer
    gettimeofday(&end, NULL);   
    // Print out elapsed time
    elapsed = ((end.tv_sec*1000000.0 + end.tv_usec) -
              (start.tv_sec*1000000.0 + start.tv_usec)) / 1000000.00;
    printf("Elapsed time: %.3f\n",elapsed);

    

    // dump to ppm
    char filename_with_path[256];

    // make sure output filename is not too long for buffer
    assert(strlen(argv[4]) < 256);
    assert(strlen(argv[4]) < 256 - strlen(OUT_FILE_PATH) - 1);

    // prepend output path to filename
    strcpy(filename_with_path, OUT_FILE_PATH);
    strcat(filename_with_path, argv[4]);

    ppmWrite(filename_with_path, pixmap, &pixmapMetadata);

    // clean up
    free(pixmap);

    for (auto light : scene->lights)
    {
        delete light;
    }

    scene->triangles.clear();
    scene->lights.clear();
    delete scene;

    return 0;
}

static void renderImage(
    int imgWidth,
    int imgHeight,
    float viewWidth,
    float viewHeight,
    float *ro,
    Scene *scene,
    BVH *bvhTree,
    uint8_t *pixmap)
{
    for (int imgY = 0; imgY < imgHeight; imgY++)
    {
        for (int imgX = 0; imgX < imgWidth; imgX++)
        {
            renderPixel(
                imgX,
                imgY,
                imgWidth,
                imgHeight,
                viewWidth,
                viewHeight,
                ro,
                scene,
                bvhTree,
                pixmap);
        }
    }
}

static void renderPixel(
    int imgX,
    int imgY,
    int imgWidth,
    int imgHeight,
    float viewWidth,
    float viewHeight,
    float *ro,
    Scene *scene,
    BVH *bvhTree,
    uint8_t *pixmap)
{
    const float pixelOffsetX = viewWidth / (2.0f * imgWidth);
    const float pixelOffsetY = viewHeight / (2.0f * imgHeight);
    int intersectObjIndex = -1;
    float minT = INFINITY;
    float rd[3];

    // calc rd (vector direction of ray)
    rd[0] = -0.5 * viewWidth + imgX * (viewWidth / imgWidth) + pixelOffsetX;
    rd[1] = 0.5 * viewHeight - imgY * (viewHeight / imgHeight) + pixelOffsetY;
    rd[2] = -1; // view plane is -1 world units from camera

    // normalize rd
    v3_normalize(rd, rd);

    // calc intersection(s)
    castRay(ro, rd, scene, bvhTree, &intersectObjIndex, &minT);

    float intersectPt[3];
    v3_copy(intersectPt, rd);
    v3_scale(intersectPt, minT);

    v3_add(intersectPt, intersectPt, ro);

    // assign pixel in pixmap
    int pixIndex = (imgWidth * imgY + imgX) * CHANNELS;

    if (intersectObjIndex != -1)
    {
        Color finalColor = shade(scene, intersectObjIndex, intersectPt, rd, 0);

        finalColor.clamp();

        pixmap[pixIndex] = finalColor.redInt();
        pixmap[pixIndex + 1] = finalColor.greenInt();
        pixmap[pixIndex + 2] = finalColor.blueInt();
    }
    else
    {
        // assign to background color if no intersect
        pixmap[pixIndex] = BACKGROUND_COLOR.redInt();
        pixmap[pixIndex + 1] = BACKGROUND_COLOR.greenInt();
        pixmap[pixIndex + 2] = BACKGROUND_COLOR.blueInt();
    }
}

void castRay(
    float *ro,
    float *rd,
    Scene *scene,
    BVH *bvhTree,
    int *intersectObjIndex,
    float *t)
{
    *t = INFINITY;

    // loop while not at leaf node
    while() {
    // check for intersect with left and right child of BVH tree

    }

    
    /*
    for (int i = 0; i < scene->triangles.size(); i++)
    {
        float wkgT = intersectTriangle(
            ro, rd, 
            vertexAtIndex(scene, scene->triangles[i].v0), 
            vertexAtIndex(scene, scene->triangles[i].v1), 
            vertexAtIndex(scene, scene->triangles[i].v2));

        // check if minimum was updated
        if (wkgT > 0 && wkgT < *t)
        {
            *t = wkgT;
            *intersectObjIndex = i;
        }
    }*/

}

bool checkShadow(
    Scene *scene,
    int intersectObjIndex,
    float *intersectPt,
    float *lightVec,
    float lightDistance)
{
    for (int i = 0; i < scene->triangles.size(); i++)
    {
        if (i != intersectObjIndex)
        {
            float wkgT = intersectTriangle(
                intersectPt, lightVec, 
                vertexAtIndex(scene, scene->triangles[i].v0), 
                vertexAtIndex(scene, scene->triangles[i].v1), 
                vertexAtIndex(scene, scene->triangles[i].v2));

            // Check if in shadow
            if (wkgT < lightDistance && wkgT > 0)
            {
                // done once object is found b/w intersect & light
                return true;
            }
        }
    }

    return false;
}

Color directShade(
    Scene *scene,
    int intersectObjIndex,
    float *intersectPt,
    float *rd,
    Color lightColor,
    float *lightVec)
{
    float N[3];
    float R[3];
    float V[3];

    int materialIndex = scene->triangles[intersectObjIndex].materialIndex;

    getTriangleNormal(
        N, 
        vertexAtIndex(scene, scene->triangles[intersectObjIndex].v0), 
        vertexAtIndex(scene, scene->triangles[intersectObjIndex].v1), 
        vertexAtIndex(scene, scene->triangles[intersectObjIndex].v2));

    if (v3_dot_product(rd, N) > 0)
    {
        v3_scale(N, -1.0f);
    }

    v3_copy(V, rd);
    // flip view vector to point towards camera
    v3_scale(V, -1.0f);

    float incommingL[3];
    v3_copy(incommingL, lightVec);
    v3_scale(incommingL, -1.0f);

    v3_reflect(R, incommingL, N);
    v3_normalize(R, R);

    Color diffComponent;

    // calculate diffuse component if light ray is not parallel/misses
    float lightAngleDot = v3_dot_product(N, lightVec);

    if (lightAngleDot > 0)
    {
        
        diffComponent = scene->materials[materialIndex].diff * lightColor * lightAngleDot;
    
    }

    // calculate specular component if reflect is not parallel
    Color specComponent;
    float reflectAngleDot = v3_dot_product(V, R);

    if (reflectAngleDot > 0 && lightAngleDot > 0)
    {
        float highlightComponent = powf(reflectAngleDot, DEFAULT_SHININESS);

        specComponent = scene->materials[materialIndex].spec * lightColor * highlightComponent;
    }

    return (diffComponent + specComponent);
    // return diffComponent;
}

Color shade(
    Scene *scene,
    int intersectObjIndex,
    float *intersectPt,
    float *rd,
    int level)
{
    Color colorLight;
    Color colorRef;

    // base case
    if (level > MAX_RECURSION)
        return {0.0f, 0.0f, 0.0f};
    else
    {
        // get reflection vector of incoming ray
        float R[3];
        float N[3];

        getTriangleNormal(
            N, 
            vertexAtIndex(scene, scene->triangles[intersectObjIndex].v0), 
            vertexAtIndex(scene, scene->triangles[intersectObjIndex].v1), 
            vertexAtIndex(scene, scene->triangles[intersectObjIndex].v2));

        v3_reflect(R, rd, N);
        v3_normalize(R, R);

        // offset origin along normal to avoid self intersection
        float dR[3];
        float intersectPtOffset[3];
        v3_copy(dR, R);
        v3_scale(dR, 0.001);

        v3_add(intersectPtOffset, dR, intersectPt);

        // cast ray from intersect in the direction of the reflect
        int mIntersectObjIndex = -1;
        float t = INFINITY;

        castRay(intersectPtOffset, R, scene, &mIntersectObjIndex, &t);

        if (mIntersectObjIndex == -1)
            colorRef = BACKGROUND_COLOR;
        else
        {
            float mIntersectPt[3];
            v3_copy(mIntersectPt, R);
            v3_scale(mIntersectPt, t);
            v3_add(mIntersectPt, mIntersectPt, intersectPtOffset);

            colorRef = shade(scene, mIntersectObjIndex, mIntersectPt, R, level + 1);
        }

        for (const auto light : scene->lights)
        {
            float lightVec[3];
            v3_from_points(lightVec, intersectPt, light->getPosition());
            float lightDist = v3_length(lightVec);
            v3_normalize(lightVec, lightVec);

            if (!checkShadow(scene, intersectObjIndex, intersectPt, lightVec, lightDist))
            {
                // calculate attenuation factors
                float radAttn = 1.0f / (light->getRadA0() + light->getRadA1() * lightDist + light->getRadA2() * lightDist * lightDist);
                float angAttn = 1.0f;
                float lightDir[3];

                v3_normalize(lightDir, light->getDirection());

                if (!float_eq(light->getTheta(), 0.0, TOLERANCE))
                {
                    angAttn = powf(v3_dot_product(lightVec, lightDir), light->getAngularA0());
                }

                Color directLight = directShade(scene, intersectObjIndex, intersectPt, rd, light->getColor(), lightVec);

                // apply attenuation
                float totalAttn = radAttn * angAttn;
                colorLight += directLight * totalAttn;
            }
        }

        Color finalColor = colorLight * (1.0f - scene->materials[scene->triangles[intersectObjIndex].materialIndex].reflection) + colorRef * scene->materials[scene->triangles[intersectObjIndex].materialIndex].reflection;

        return finalColor;
        // return colorRef;
    }
}

float *vertexAtIndex(Scene *scene, int index)
{
    return &scene->vertices[index * 3];
}
