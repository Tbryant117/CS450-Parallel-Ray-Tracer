#include "sceneParser.h"

void parseScene(
    char *filename,
    std::vector<SceneObject *> &sceneObjects,
    std::vector<Light *> &lights,
    float *viewWidth,
    float *viewHeight)
{

    FILE *inFile = fopen(filename, "r");

    if (inFile != NULL)
    {
        char wkgStr[64];

        // parse "magic number"
        fscanf(inFile, "%s ", wkgStr);

        assert(str_eq(wkgStr, ID_STR));

        while (!str_eq(wkgStr, "end"))
        {

            fscanf(inFile, "%s ", wkgStr);

            if (str_eq(wkgStr, "camera"))
            {

                float propertyVal = 0.0f;

                fscanf(inFile, "%s %f ", wkgStr, &propertyVal);

                if (str_eq(wkgStr, "width:"))
                {
                    *viewWidth = propertyVal;

                    fscanf(inFile, "height: %f; ", viewHeight);
                }
                else
                {
                    *viewHeight = propertyVal;

                    fscanf(inFile, "width: %f; ", viewWidth);
                }
            }
            else if (str_eq(wkgStr, "sphere"))
            {
                float pos[3];
                float diff[3] = {0.0f, 0.0f, 0.0f};
                float spec[3] = {0.0f, 0.0f, 0.0f};
                float reflection = 0.0f;
                float radius;
                char textureFilename[64] = "\0";

                do
                {
                    fscanf(inFile, "%s ", wkgStr);

                    if (str_eq(wkgStr, "c_diff:"))
                    {
                        fscanf(inFile, "%f %f %f ", &diff[0], &diff[1], &diff[2]);
                    }
                    else if (str_eq(wkgStr, "position:"))
                    {
                        fscanf(inFile, "%f %f %f ", &pos[0], &pos[1], &pos[2]);
                    }
                    else if (str_eq(wkgStr, "radius:"))
                    {
                        fscanf(inFile, "%f ", &radius);
                    }
                    else if (str_eq(wkgStr, "c_spec:"))
                    {
                        fscanf(inFile, "%f %f %f ", &spec[0], &spec[1], &spec[2]);
                    }
                    else if (str_eq(wkgStr, "reflection:"))
                    {
                        fscanf(inFile, "%f", &reflection);
                    }
                    else if (str_eq(wkgStr, "texture:"))
                    {
                        fscanf(inFile, "%64s", textureFilename);
                    }

                } while (!str_eq(wkgStr, ";"));

                if (textureFilename[0] == '\0')
                {
                    sceneObjects.push_back(new Sphere(
                        {diff[0], diff[1], diff[2]},
                        {spec[0], spec[1], spec[2]},
                        reflection,
                        pos,
                        radius));
                }
                else
                {
                    sceneObjects.push_back(new Sphere(
                        {diff[0], diff[1], diff[2]}, 
                        {spec[0], spec[1], spec[2]}, 
                        reflection, 
                        pos, 
                        radius, 
                        textureFilename));
                }
            }
            else if (str_eq(wkgStr, "plane"))
            {
                float pos[3];
                float diff[3] = {0.0f, 0.0f, 0.0f};
                float spec[3] = {0.0f, 0.0f, 0.0f};
                float n[3];
                float reflection = 0.0f;

                do
                {
                    fscanf(inFile, "%s ", wkgStr);

                    if (str_eq(wkgStr, "c_diff:"))
                    {
                        fscanf(inFile, "%f %f %f ", &diff[0], &diff[1], &diff[2]);
                    }
                    else if (str_eq(wkgStr, "position:"))
                    {
                        fscanf(inFile, "%f %f %f ", &pos[0], &pos[1], &pos[2]);
                    }
                    else if (str_eq(wkgStr, "normal:"))
                    {
                        fscanf(inFile, "%f %f %f ", &n[0], &n[1], &n[2]);
                    }
                    else if (str_eq(wkgStr, "c_spec:"))
                    {
                        fscanf(inFile, "%f %f %f ", &spec[0], &spec[1], &spec[2]);
                    }
                    else if (str_eq(wkgStr, "reflection:"))
                    {
                        fscanf(inFile, "%f", &reflection);
                    }
                } while (!str_eq(wkgStr, ";"));

                sceneObjects.push_back(new Plane({diff[0], diff[1], diff[2]}, {spec[0], spec[1], spec[2]}, reflection, pos, n));
            }
            if (str_eq(wkgStr, "triangle"))
            {
                float v0[3], v1[3], v2[3];
                float diff[3] = {0.0f, 0.0f, 0.0f};
                float spec[3] = {0.0f, 0.0f, 0.0f};
                float reflection = 0.0f;

                do
                {
                    fscanf(inFile, "%s ", wkgStr);

                    if (str_eq(wkgStr, "v0:"))
                    {
                        fscanf(inFile, "%f %f %f ", &v0[0], &v0[1], &v0[2]);
                    }
                    else if (str_eq(wkgStr, "v1:"))
                    {
                        fscanf(inFile, "%f %f %f ", &v1[0], &v1[1], &v1[2]);
                    }
                    else if (str_eq(wkgStr, "v2:"))
                    {
                        fscanf(inFile, "%f %f %f ", &v2[0], &v2[1], &v2[2]);
                    }
                    else if (str_eq(wkgStr, "c_diff:"))
                    {
                        fscanf(inFile, "%f %f %f ", &diff[0], &diff[1], &diff[2]);
                    }
                    else if (str_eq(wkgStr, "c_spec:"))
                    {
                        fscanf(inFile, "%f %f %f ", &spec[0], &spec[1], &spec[2]);
                    }
                    else if (str_eq(wkgStr, "reflection:"))
                    {
                        fscanf(inFile, "%f", &reflection);
                    }
                } while (!str_eq(wkgStr, ";"));

                sceneObjects.push_back(new Triangle({diff[0], diff[1], diff[2]}, {spec[0], spec[1], spec[2]}, reflection, v0, v1, v2));
            }

            else if (str_eq(wkgStr, "light"))
            {
                float pos[3];
                float r, g, b;
                float direction[3];
                float rad_coeff[3];
                float theta = 0;
                float angular_a0;

                do
                {
                    fscanf(inFile, "%s ", wkgStr);

                    if (str_eq(wkgStr, "position:"))
                    {
                        fscanf(inFile, "%f %f %f ", &pos[0], &pos[1], &pos[2]);
                    }
                    else if (str_eq(wkgStr, "color:"))
                    {
                        fscanf(inFile, "%f %f %f", &r, &g, &b);
                    }
                    else if (str_eq(wkgStr, "direction:"))
                    {
                        fscanf(inFile, "%f %f %f ", &direction[0], &direction[1], &direction[2]);
                    }
                    else if (str_eq(wkgStr, "radial_a0:"))
                    {
                        fscanf(inFile, "%f ", &rad_coeff[0]);
                    }
                    else if (str_eq(wkgStr, "radial_a1:"))
                    {
                        fscanf(inFile, "%f ", &rad_coeff[1]);
                    }
                    else if (str_eq(wkgStr, "radial_a2:"))
                    {
                        fscanf(inFile, "%f ", &rad_coeff[2]);
                    }
                    else if (str_eq(wkgStr, "theta:"))
                    {
                        fscanf(inFile, "%f ", &theta);
                    }
                    else if (str_eq(wkgStr, "angular_a0:"))
                    {
                        fscanf(inFile, "%f ", &angular_a0);
                    }

                } while (!str_eq(wkgStr, ";"));

                lights.push_back(new Light(pos, {r, g, b}, direction, rad_coeff, theta, angular_a0));
            }
        }

        fclose(inFile);
    }
}

bool str_eq(const char *s1, const char *s2)
{
    return strcmp(s1, s2) == 0;
}