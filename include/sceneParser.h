#ifndef SCENE_PARSER_H
#define SCENE_PARSER_H

#include <stdio.h>
#include <vector>
#include "scene.h"
#include <assert.h>
#include "objParser.h"
#define ID_STR "img410scene"

void parseScene(char *filename, Scene *scene);

bool str_eq(const char *s1, const char *s2);

/*
Scene File Grammar:
File ← "img410scene" Object+ "end"
Object ← name_identifier Property* ";\s*"
Property ← key_identifier Value
Value ← "%f" | ("%f %f %f")
*/




#endif