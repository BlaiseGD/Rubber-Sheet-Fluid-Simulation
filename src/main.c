#define RAYMATH_IMPLEMENTATION
#define _USE_MATH_DEFINES
#include "render.h"
#include "grid.h"
#include "raymath.h"
#include "math.h"
#include "physics.h"
#include "stdlib.h"
#include "stdbool.h"
//#include "stdio.h" //for checking debugging through printing to console

int main(void){

	//TODO: MAKE GAUSSIAN BUMP AT CLICK COORDS AND ADD RIPPLE FROM POINT SOURCE
	const int SCREEN_WIDTH = 1600;
	const int SCREEN_HEIGHT = 900;

	const Vector3 origin = (Vector3){0.0f, 0.0f, 0.0f};

	//SetConfigFlags(FLAG_FULLSCREEN_MODE);		maybe later
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "3d camera free");
	Grid mainGrid;
	mainGrid.gridDim = GRID_DIMENSION; //10x10
	mainGrid.spacing = 1.0f;
	mainGrid.gridArray = (float*)malloc(sizeof(float) * GRID_DIMENSION * GRID_DIMENSION);

	float cameraX = 20.0f;
	float cameraY = 22.0f;
	float cameraZ = 20.0f;

	Camera3D camera = {0};
	camera.up = (Vector3){0.0f, 0.0f, 1.0f}; //changing to xyz instead of xzy (xzy is an odd default behavior)
	camera.position = (Vector3){cameraX, cameraY, cameraZ};
	camera.target = origin;
	camera.fovy = 60.0f; //y fov is 45 deg
	camera.projection = CAMERA_PERSPECTIVE;

	Body cube;
	cube.shape = SHAPE_CUBE;
	cube.position = (Vector3){0.0f, 0.0f, 35.0f};
	cube.velocity = (Vector3){0.0f, 0.0f, 0.0f};
	cube.mass = 10.0f; 	//I just put in an arbitrary one for now
	cube.size = 2.0f;	//this is it's l, w, & h
	cube.color = RED;
	cube.outline_color = BLACK;

	float theta = 0.0f;
	bool toggleMesh = true;

	EnableCursor();
	SetTargetFPS(60);
	//float elapsedTime = 0.0f;
	while(!WindowShouldClose()){
		float dt = GetFrameTime();
		UpdateCamera(&camera, CAMERA_CUSTOM);
		if(IsKeyPressed(KEY_Z)){
			camera.position = Vector3RotateByAxisAngle(camera.position, (Vector3){0.0f, 0.0f, 1.0f}, 15.0f*DEG2RAD);
		}
		if(IsKeyPressed(KEY_T)) theta += 15.0f;
		if(IsKeyPressed(KEY_F11) || IsKeyPressed(KEY_F)) ToggleBorderlessWindowed();
		if(IsKeyPressed(KEY_M)) toggleMesh = !toggleMesh;
		BeginDrawing();
		ClearBackground(RAYWHITE);
		BeginMode3D(camera);
			

			if(toggleMesh == true) drawMesh();
			//drawBody(&cube);


			//THIS IS TESTING THE RENDERING OF WAVES
			//populate the gridArray with sin values
			for(int i = 0; i < GRID_DIMENSION; i++){
				for(int j = 0; j < GRID_DIMENSION; j++){
					//higher resolution through higher grid dim val and higher # of pts per wavelength makes it look smoother
					//mainGrid.gridArray[i*GRID_DIMENSION + j] = planeWaveXY(toWorld(&mainGrid, i), toWorld(&mainGrid, j), GetTime(), 1, 16, 2, DEG2RAD*theta);
					//mainGrid.gridArray[i*GRID_DIMENSION + j] = gaussianBump(toWorld(&mainGrid, i), toWorld(&mainGrid, 15), toWorld(&mainGrid, j), toWorld(&mainGrid,15 ), 8, 2);
					mainGrid.gridArray[i*GRID_DIMENSION + j] = huygensPrinciple(toWorld(&mainGrid, i), toWorld(&mainGrid, 15), toWorld(&mainGrid, j), toWorld(&mainGrid,15 ), GetTime(), 1, 8, 2);
				}
			}
			//draw the sin curve
			drawWave(&mainGrid);
		EndMode3D();
		EndDrawing();
		//elapsedTime += dt;	//may need this later
		updateBody(&cube, dt);
	}
	CloseWindow();
	return 0;
}
