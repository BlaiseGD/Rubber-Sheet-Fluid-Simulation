#include "render.h"
#include "grid.h"
#include "raylib.h"
//#include "raymath.h" will likely need
#include "rlgl.h"

void drawBody(const Body *b){
	//DEFAULT CASE IS CUBE
	switch(b->shape){
		case SHAPE_CUBE:
			DrawCube(b->position, b->size, b->size, b->size, b->color);
			DrawCubeWires(b->position, b->size, b->size, b->size, b->outline_color);
			break;
		case SHAPE_SPHERE:
			DrawSphere(b->position, bodyHalfHeight(b), b->color);
			DrawSphereWires(b->position, bodyHalfHeight(b), 6, 6, b->outline_color);
			break;
		default:
			DrawCube(b->position, b->size, b->size, b->size, b->color);
			DrawCubeWires(b->position, b->size, b->size, b->size, b->outline_color);
			break;
	}
}


void drawMesh(){
	rlPushMatrix();
	rlRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	DrawGrid(GRID_DIMENSION, 1.0f); //how the grid is subdivided, distance between each subdivision (10x10, 1.0 spacing)
	rlPopMatrix();
}

void drawWave(const Grid *g){

	int dim = g->gridDim;
	for(int i = 0; i < dim - 1; i++){
		for(int j = 0; j < dim - 1; j++){
			//bounds guard	
			if(i < dim - 1){
				//drawing the (i, j) to (i+1, j) neighbor
				DrawLine3D((Vector3){toWorld(g, i), toWorld(g, j), g->gridArray[i * dim + j]}, (Vector3){toWorld(g, i+1), toWorld(g, j), g->gridArray[(i+1)*dim + j]}, RED);
			}
			if(j < dim - 1){
				//drawing from the (i, j) to the (i, j+1) neighbor
				DrawLine3D((Vector3){toWorld(g, i), toWorld(g, j), g->gridArray[i * dim + j]}, (Vector3){toWorld(g, i), toWorld(g, j+1), g->gridArray[i*dim + (j+1)]}, RED);
			}
		}
	}
}
