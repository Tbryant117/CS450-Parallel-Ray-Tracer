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

    float viewWidth;
    float viewHeight;

    std::vector<SceneObject *> sceneObjects;
    sceneObjects.reserve(MAX_OBJECTS);

    std::vector<Light *> lights;
    lights.reserve(MAX_OBJECTS);

    // parse scene file
    parseScene(argv[3], sceneObjects, lights, &viewWidth, &viewHeight);

    float pixelOffsetX = viewWidth / (2.0f * imgWidth);
    float pixelOffsetY = viewHeight / (2.0f * imgHeight);

    // loop over img width, height
    for (int imgY = 0; imgY < imgHeight; imgY++)
    {
        for (int imgX = 0; imgX < imgWidth; imgX++)
        {
            SceneObject *intersectObj = NULL;
            float minT = INFINITY;
            float rd[3];

            // calc rd (vector direction of ray)
            rd[0] = -0.5 * viewWidth + imgX * (viewWidth / imgWidth) + pixelOffsetX;
            rd[1] = 0.5 * viewHeight - imgY * (viewHeight / imgHeight) + pixelOffsetY;
            rd[2] = -1; // view plane is -1 world units from camera

            // normalize rd
            v3_normalize(rd, rd);

            // calc intersection(s)
            castRay(ro, rd, sceneObjects, &minT, intersectObj);

            float intersectPt[3];
            v3_copy(intersectPt, rd);
            v3_scale(intersectPt, minT);

            v3_add(intersectPt, intersectPt, ro);

            // assign pixel in pixmap
            int pixIndex = (imgWidth * imgY + imgX) * CHANNELS;

            if (intersectObj != NULL)
            {
                Color finalColor = shade(sceneObjects, lights, intersectObj, intersectPt, rd, 0);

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
    }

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

    for (auto obj : sceneObjects)
    {
        delete obj;
    }
    for (auto light : lights)
    {
        delete light;
    }

    sceneObjects.clear();
    lights.clear();

    return 0;
}

void castRay(
    float *ro,
    float *rd,
    std::vector<SceneObject *> &sceneObjects,
    float *t,
    SceneObject *&intersectObj)
{
    *t = INFINITY;

    for (const auto &obj : sceneObjects)
    {
        float wkgT = obj->intersect(ro, rd);

        // check if minimum was updated
        if (wkgT > 0 && wkgT < *t)
        {
            *t = wkgT;
            intersectObj = obj;
        }
    }
}

bool checkShadow(
    std::vector<SceneObject *> &sceneObjects,
    SceneObject *intersectObj,
    float *intersectPt,
    float *lightVec,
    float lightDistance)
{
    for (auto const obj : sceneObjects)
    {
        if (obj != intersectObj)
        {
            float wkgT = obj->intersect(intersectPt, lightVec);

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
    SceneObject *intersectObj,
    float *intersectPt,
    float *rd,
    Color lightColor,
    float *lightVec)
{
    float N[3];
    float R[3];
    float V[3];

    intersectObj->getNormal(N, intersectPt);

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
        if (intersectObj)
        diffComponent = intersectObj->getColor(intersectPt) * lightColor * lightAngleDot;
    }

    // calculate specular component if reflect is not parallel
    Color specComponent;
    float reflectAngleDot = v3_dot_product(V, R);

    if (reflectAngleDot > 0 && lightAngleDot > 0)
    {
        float highlightComponent = powf(reflectAngleDot, DEFAULT_SHININESS);

        specComponent = intersectObj->getSpec() * lightColor * highlightComponent;
    }

    return (diffComponent + specComponent);
    // return diffComponent;
}

Color shade(
    std::vector<SceneObject *> &sceneObjects,
    std::vector<Light *> &lights,
    SceneObject *intersectObj,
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
        intersectObj->getNormal(N, intersectPt);

        v3_reflect(R, rd, N);
        v3_normalize(R, R);

        // offset origin along normal to avoid self intersection
        float dR[3];
        float intersectPtOffset[3];
        v3_copy(dR, R);
        v3_scale(dR, 0.001);

        v3_add(intersectPtOffset, dR, intersectPt);

        // cast ray from intersect in the direction of the reflect
        SceneObject *mIntersectObj = NULL;
        float t = INFINITY;

        castRay(intersectPtOffset, R, sceneObjects, &t, mIntersectObj);

        if (mIntersectObj == NULL)
            colorRef = BACKGROUND_COLOR;
        else
        {
            float mIntersectPt[3];
            v3_copy(mIntersectPt, R);
            v3_scale(mIntersectPt, t);
            v3_add(mIntersectPt, mIntersectPt, intersectPtOffset);

            colorRef = shade(sceneObjects, lights, mIntersectObj, mIntersectPt, R, level + 1);
        }

        for (const auto light : lights)
        {
            float lightVec[3];
            v3_from_points(lightVec, intersectPt, light->getPosition());
            float lightDist = v3_length(lightVec);
            v3_normalize(lightVec, lightVec);

            if (!checkShadow(sceneObjects, intersectObj, intersectPt, lightVec, lightDist))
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

                Color directLight = directShade(intersectObj, intersectPt, rd, light->getColor(), lightVec);

                // apply attenuation
                float totalAttn = radAttn * angAttn;
                colorLight += directLight * totalAttn;
            }
        }

        Color finalColor = colorLight * (1.0f - intersectObj->reflectivity()) + colorRef * intersectObj->reflectivity();

        return finalColor;
        // return colorRef;
    }
}
