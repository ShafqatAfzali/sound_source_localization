#include <dsp.h>
#include "my_cc.h"
#include "arm_math.h"
#include "print.h"
#include <stdlib.h>



float32_t tt_av_shift[2*xx_length]={0};
//float32_t tt_av_shift[2]={0};


//returnerer tids shifte mellom signalene (delta_t) basert på enkel kryss korrelasjon
float32_t kryss_korrelasjon_dt(float32_t *sig1, float32_t *sig2){
	//finner optimal tidskifte
	float32_t max_delay=mik_dist/343;

	float32_t time_index=1.0f/sampling_f;

	int32_t time_shift=round(max_delay/time_index)+10;

	//j er min shift index
	for(int32_t j=-time_shift; j<time_shift; j++){
		float32_t tt_av_j=0;
		for(int32_t i=0; i<xx_length; i++){

            int32_t k = i + j;

            if(k >= 0 && k < xx_length){
                tt_av_j += sig1[i] * sig2[k];
            }
		}
		tt_av_shift[j + time_shift] = tt_av_j;
	}


	//finner max kryss-korrelasjonen i tt_av_shift
	float32_t max_t=0;
	for(int32_t i=0; i<xx_length; i++){

		if(tt_av_shift[i]>max_t){
			max_t=tt_av_shift[i];
		}

	}


	float32_t delta_t=0;

	// hvilken indez max ble funnet ganget med 1/samplingsfrekvensen gir oss max_delta_t
    for (int32_t i=0; i < xx_length; i++) {
        if (tt_av_shift[i] == max_t) {
        	delta_t = (float32_t)(i - time_shift) / sampling_f;
        }
    }


	return delta_t;
}



float32_t find_angle(float32_t tidsforsyv){
	float32_t cos_theta = (tidsforsyv * 343)/mik_dist;
    if(cos_theta > 1.0f) {
    	cos_theta=1.0f;
    }
    if(cos_theta < -1.0f) {
    	cos_theta=-1.0f;
    }


	float32_t angle_rad = acosf(cos_theta);

	float32_t angle_deg = angle_rad * 180.0f / 3.14159f;

	return angle_deg;
}

