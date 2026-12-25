#include "physics.h"
#include "math.h"

//test renderer using sine (closed form)
float travelingWave(float x, float t, float amp, float wl, float freq){
	float k = (2*PI) / wl;
	float angularFreq = 2*PI * freq;
	float angle = k*x - angularFreq*t;

	return amp * sinf(angle);
}
