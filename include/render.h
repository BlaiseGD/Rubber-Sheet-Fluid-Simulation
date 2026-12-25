#ifndef RENDER_H
#define RENDER_H
#pragma once

#include "body.h"
#include "grid.h"

void drawMesh();
void drawBody(const Body *b);
void drawWave(const Grid *g);

#endif
