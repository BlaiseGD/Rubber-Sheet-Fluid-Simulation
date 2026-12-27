#pragma once
#ifndef GRID_H
#define GRID_H

#define GRID_DIMENSION 30
#define GRID_SPACING 0.5f

//grid will be defined as square
typedef struct{
	int gridDim;
	float spacing;		//spacing for world scaling
	float* gridArray;	//declare the grid array with float values. Stores heights for i, j coords
	
}Grid;

#endif

//since it's a very small helper function, it stays in header. More complex functions go in .c files
static inline float toWorld(const Grid *g, float index){
	return (index - (GRID_DIMENSION - 1) / 2.0f) * g->spacing; 
}

