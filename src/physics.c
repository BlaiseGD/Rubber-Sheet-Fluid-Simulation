#include "physics.h"
#include "math.h"
//test renderer using plane wave
//A*sin(k1*x + k2*y - wt + phi)
float planeWaveXY(float x, float y, float t, float amp, float wl, float freq, float theta){
	float k = (2*PI) / wl;
	//angFreq = w / omega
	float angularFreq = 2*PI * freq;
	//theta is angle between direction wave is traveling and x-axis
	float k1 = k * cosf(theta);
	float k2 = k * sinf(theta);
	float angle = k1*x + k2*y - angularFreq*t;

	return amp * sinf(angle);
}
