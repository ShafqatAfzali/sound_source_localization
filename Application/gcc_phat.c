/*#include "gcc_phat.h"
#include "arm_math.h"
#include "print.h"
#define FFT_LENGTH 2*xx_length

// buffere
float32_t fft_in1[FFT_LENGTH];
float32_t fft_in2[FFT_LENGTH];
float32_t fft_out1[FFT_LENGTH];
float32_t fft_out2[FFT_LENGTH];
float32_t kryss_spekt[FFT_LENGTH];
float32_t ifft_out[FFT_LENGTH];
arm_rfft_fast_instance_f32 fft_instance;

float32_t gcc_phat(float32_t *sig1, float32_t *sig2){

	//zero padder her
    for(int i=0;i<FFT_LENGTH;i++){
    	if(i<xx_length){
    		fft_in1[i]=sig1[i];
    		fft_in2[i]=sig2[i];
    	} else{
    		fft_in1[i]=0.0f;
    		fft_in2[i]=0.0f;
    	}
    }

    // tar fft for hver signal
    arm_rfft_fast_f32(&fft_instance, fft_in1, fft_out1, 0);
    arm_rfft_fast_f32(&fft_instance, fft_in2, fft_out2, 0);

    //tar kryss power spektrumet integralet av X1xX2*
    for(int i=0; i<(FFT_LENGTH/2); i++){
        float re1 = fft_out1[2*i];
        float im1 = fft_out1[2*i+1];
        float re2 = fft_out2[2*i];
        float im2 = fft_out2[2*i+1];

        float re = re1*re2 + im1*im2;
        float im = im1*re2 - re1*im2;


        float abs = sqrtf(re*re + im*im) + 1e-10f;
        kryss_spekt[2*i]   = re / abs;
        kryss_spekt[2*i+1] = im / abs;
    }

    arm_rfft_fast_f32(&fft_instance, kryss_spekt, ifft_out, 1);


    float max_val = ifft_out[0];
    for(int i=1;i<FFT_LENGTH*2;i++){
        if(ifft_out[i] > max_val){
            max_val = ifft_out[i];
        }
    }



	float32_t delta_t=0;

	// hvilken indez max ble funnet ganget med 1/samplingsfrekvensen gir oss max_delta_t
    for (int32_t i=0; i < xx_length; i++) {
        if (ifft_out[i] == max_val) {
        	delta_t = (float32_t)(i - xx_length) / sampling_f;
        }
    }

    return delta_t;
}
*/
