#include "physics.h"
#include "math.h"
//test renderer using plane wave
//A*sin(k1*x + k2*y - wt + phi)
float planeWaveXY(float x, float y, float t, float amp, float wl, float freq, float theta){
	float k = (2 * PI) / wl;
	//angFreq = w / omega
	float angularFreq = 2 * PI * freq;
	//theta is angle between direction wave is traveling and x-axis
	float k1 = k * cosf(theta);
	float k2 = k * sinf(theta);
	float angle = k1 * x + k2 * y - angularFreq * t;

	return amp * sinf(angle);
}

//(x_0, z_0) coords for bump's peak
//the std dev controls the radius of the bump, amp is the max height of bump
float gaussianBump(float x, float x_0, float z, float z_0, float amp, float sigma){
	float dispX = x - x_0;
	float dispZ = z - z_0;
	return amp * expf(-1 * (dispX * dispX + dispZ * dispZ) / (2 * sigma * sigma));
}

//this causes the circular wiggle
float huygensPrinciple(float x, float x_0, float y, float y_0, float t, float amp, float wl, float freq){
	float dispX = x - x_0;
	float dispY = y - y_0;
	float k = (2 * PI) / wl;
	float r = hypotf(dispX, dispY);
	float angularFreq = 2 * PI * freq;
	float angle = k * r - angularFreq * t;
	return (1 / sqrtf(r)) * amp * sinf(angle);
}
