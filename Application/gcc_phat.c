/*#include "gcc_phat.h"
#include "arm_math.h"
#include "print.h"
#include "dsp.h"
#include "cmsis_os2.h"

#define FFT_LENGTH (2*xx_length)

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
            //print("fft_in1: %.6f\n", fft_in1[i]);
            //print("fft_in2: %.6f\n", fft_in2[i]);
        } else{
            fft_in1[i]=0.0f;
            fft_in2[i]=0.0f;
        }
    }

    // tar fft for hver signal
    arm_rfft_fast_f32(&fft_instance, fft_in1, fft_out1, 0);
    arm_rfft_fast_f32(&fft_instance, fft_in2, fft_out2, 0);

    //size_t fft_out_length = sizeof(fft_out1)/sizeof(fft_out1[0]);
    //print("size of fft_out: %d\n", fft_out_length);

    for(int i=0; i<FFT_LENGTH; i++){
        //print("fft_out1: %.6f\n", fft_out1[i]);
        //print("fft_out2: %.6f\n", fft_out2[i]);
    }

    //tar kryss power spektrumet integralet av (X1*X2)
    //tar kryss power spektrumet integralet av (X1*X2)

    for(int i = 0; i < (FFT_LENGTH/2); i++){

        float32_t re1, im1, re2, im2;

        if(i == 0){
            re1 = fft_out1[0];
            im1 = 0.0f;
            re2 = fft_out2[0];
            im2 = 0.0f;
        }
        else if(i == FFT_LENGTH/2){
            re1 = fft_out1[1];
            im1 = 0.0f;
            re2 = fft_out2[1];
            im2 = 0.0f;
        }
        else{
            re1 = fft_out1[2*i];
            im1 = fft_out1[2*i+1];
            re2 = fft_out2[2*i];
            im2 = fft_out2[2*i+1];
        }

        //print("rel1: %.6f\n", re1);
        //print("im1: %.6f\n", im1);
        //print("rel2: %.6f\n", re2);
        //print("im2: %.6f\n", im2);

        // X1 * conj(X2)
        float32_t re = re1*re2 + im1*im2;
        float32_t im = im1*re2 - re1*im2;

        float32_t mag = sqrtf(re*re + im*im) + 1e-10f;

        //print("rel: %.6f\n", re);
        //print("im: %.6f\n", im);
        //print("mag: %.6f\n", mag);

        kryss_spekt[2*i]   = re / mag;
        kryss_spekt[2*i+1] = im / mag;

        //print("kryss spekter reel del: %.6f\n", kryss_spekt[2*i]);
        //print("kryss spekter im del: %.6f\n", kryss_spekt[2*i+1]);
    }

    // tar ifft
    arm_rfft_fast_f32(&fft_instance, kryss_spekt, ifft_out, 1);

    // begrens søk til fysisk mulig delay
    int max_lag = (int)(sampling_f * mik_dist / 343.0f);

    int best_lag = 0;
    float32_t max_val = -1e9f;

    for(int i = -max_lag; i <= max_lag; i++){
        int idx = (i + FFT_LENGTH) % FFT_LENGTH;

        if(ifft_out[idx] > max_val){
            max_val = ifft_out[idx];
            best_lag = i;
        }
    }

    float32_t delta_t = (float32_t)best_lag / sampling_f;

    print("delta_t: %.6f\n", delta_t);


    return delta_t;
}

*/
