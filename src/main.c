#define RAYMATH_IMPLEMENTATION
#define _USE_MATH_DEFINES
#include "render.h"
#include "grid.h"
#include "raymath.h"
#include "math.h"
#include "physics.h"
//#include "stdio.h" //for checking debugging through printing to console

int main(void){

	//TODO: ADD SPACING
	//TODO: START IMPLEMENTING GAUSSIAN BUMP
	const int SCREEN_WIDTH = 1600;
	const int SCREEN_HEIGHT = 900;
	const int GRID_DIMENSION = 30;

	const Vector3 origin = (Vector3){0.0f, 0.0f, 0.0f};

	//SetConfigFlags(FLAG_FULLSCREEN_MODE);		maybe later
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "3d camera free");
	Grid mainGrid;
	mainGrid.gridDim = GRID_DIMENSION; //10x10
	mainGrid.gridArray = (float*)malloc(sizeof(float) * GRID_DIMENSION * GRID_DIMENSION);

	float cameraX = 18.0f;
	float cameraY = 18.0f;
	float cameraZ = 18.0f;

	Camera3D camera = {0};
	camera.position = (Vector3){cameraX, cameraY, cameraZ};
	camera.target = origin;
	camera.up = (Vector3){0.0f, 0.0f, 1.0f}; //changing to xyz instead of xzy (xzy is an odd default behavior)
	camera.fovy = 45.0f; //y fov is 45 deg
	camera.projection = CAMERA_PERSPECTIVE;

	Body cube;
	cube.shape = SHAPE_CUBE;
	cube.position = (Vector3){0.0f, 0.0f, 35.0f};
	cube.velocity = (Vector3){0.0f, 0.0f, 0.0f};
	cube.mass = 10.0f; 	//I just put in an arbitrary one for now
	cube.size = 2.0f;	//this is it's l, w, & h
	cube.color = RED;
	cube.outline_color = BLACK;

	EnableCursor();
	SetTargetFPS(60);
	//float elapsedTime = 0.0f;
	while(!WindowShouldClose()){
		float dt = GetFrameTime();
		UpdateCamera(&camera, CAMERA_CUSTOM);
		if(IsKeyPressed(KEY_Z)){
			camera.position = Vector3RotateByAxisAngle(camera.position, (Vector3){0.0f, 0.0f, 1.0f}, 30.0f*DEG2RAD);
		}
		BeginDrawing();
		ClearBackground(RAYWHITE);
		BeginMode3D(camera);
			drawMesh(&mainGrid);
			drawBody(&cube);


			//THIS IS TESTING THE RENDERING OF WAVES
			//populate the gridArray with sin values
			for(int i = 0; i < GRID_DIMENSION; i++){
				for(int j = 0; j < GRID_DIMENSION; j++){
					//make sure to only draw if it's within the amplitude of the sine function
					mainGrid.i = i;
					mainGrid.j = j;
					//higher resolution through higher grid dim val and higher # of pts per wavelength makes it look smoother
					mainGrid.gridArray[i*GRID_DIMENSION + j] = travelingWave(i, GetTime(), 1, 16, 2);
				}
			}
			//draw the sin curve
			for(int i = 0; i < GRID_DIMENSION - 1; i++){
				DrawLine3D((Vector3){i, 0, mainGrid.gridArray[i * GRID_DIMENSION]}, (Vector3){i+1, 0, mainGrid.gridArray[(i+1)*GRID_DIMENSION]}, RED);
			}
			
		EndMode3D();
		EndDrawing();
		//elapsedTime += dt;	//may need this later
		updateBody(&cube, dt);
	}
	CloseWindow();
	return 0;
}
