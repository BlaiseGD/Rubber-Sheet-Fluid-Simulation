#pragma once
#ifndef PHYSICS_H
#define PHYSICS_H

//TODO: make these to the same decimal place
#define GRAVITY    9.80665f //m/s/s
#define RHO_WATER  1000.0f
#define RHO_AIR    1.2250f //kg/m^3
#define CD_CUBE    1.05f
#define CD_SPHERE  0.47f
#define PI	   3.14159265358979323846f

#endif


float planeWaveXY(float x, float y, float t, float amplitude, float wavelength, float frequency, float theta);
float gaussianBump(float x, float x_0, float z, float z_0, float amp, float sigma);
float huygensPrinciple(float x, float x_0, float y, float y_0, float t, float amplitude, float wavelength, float frequency);
