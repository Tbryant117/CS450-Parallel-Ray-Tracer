#include "sceneParser.h"

void parseScene(char *filename, Scene *scene)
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
                float viewWidth = 0.0f;
                float viewHeight = 0.0f;
                float propertyVal = 0.0f;

                fscanf(inFile, "%s %f ", wkgStr, &propertyVal);

                if (str_eq(wkgStr, "width:"))
                {
                    viewWidth = propertyVal;

                    fscanf(inFile, "height: %f; ", &viewHeight);
                }
                else
                {
                    viewHeight = propertyVal;

                    fscanf(inFile, "width: %f; ", &viewWidth);
                }

                scene->viewWidth = viewWidth;
                scene->viewHeight = viewHeight;
                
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

                scene->lights.push_back(new Light(pos, Color(r, g, b), direction, rad_coeff, theta, angular_a0));
            }
            else if (str_eq(wkgStr, "mesh")){
                float diff[3];
                float spec[3];
                float reflection;
                char filename[256];
                float scale[3] = {1.0f, 1.0f, 1.0f};
                float translation[3] = {0.0f, 0.0f, 0.0f};

                do {

                    fscanf(inFile, "%s ", wkgStr);
                    
                    if (str_eq(wkgStr, "c_diff:"))
                    {
                        fscanf(inFile, "%f %f %f ", &diff[0], &diff[1], &diff[2]);
                    }
                    else if (str_eq(wkgStr, "c_spec:"))
                    {
                        fscanf(inFile, "%f %f %f ", &spec[0], &spec[1], &spec[2]);
                    }
                    else if (str_eq(wkgStr, "reflection:"))
                    {
                        fscanf(inFile, "%f ", &reflection);
                    }
                    else if (str_eq(wkgStr, "filename:"))
                    {
                        fscanf(inFile, "%s ", filename);
                    }
                    else if (str_eq(wkgStr, "scale:"))
                    {
                        fscanf(inFile, "%f %f %f ", &scale[0], &scale[1], &scale[2]);
                    }
                    else if (str_eq(wkgStr, "translate:"))
                    {
                        fscanf(inFile, "%f %f %f ", &translation[0], &translation[1], &translation[2]);
                    }
                } while (!str_eq(wkgStr, ";"));
                
                // create new material and add to scene
                scene->materials.push_back(Material(Color(diff[0], diff[1], diff[2]), Color(spec[0], spec[1], spec[2]), reflection));

                // parse the obj file and add vertices and triangles to scene object
                parseObjFile(
                    filename,
                    scene->materials.size() - 1,
                    scale,
                    translation,
                    scene->vertices,
                    scene->triangles);

            }
        }

        fclose(inFile);
    }
}

bool str_eq(const char *s1, const char *s2)
{
    return strcmp(s1, s2) == 0;
}