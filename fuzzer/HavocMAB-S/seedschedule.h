#ifndef SEEDSCHEDULE_H
#define SEEDSCHEDULE_H
 
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define SEED_ATTRIBUTES 20 

#include <stdint.h>
typedef uint8_t u8;
 
typedef uint32_t u32;

struct queue {
  u8* fname;                          /* File name for the test case      */
  u32 len;                            /* Input length                     */
  u32 rare;                           //-2  /*rare = total_execs - old_execs   */
  u8  cal_failed,                     /* Calibration failed?              */
      trim_done,                      /* Trimmed?                         */
      was_fuzzed,                     /* Had any fuzzing done yet?        */
      passed_det,                     /* Deterministic stages passed?     */
      has_new_cov,                    /* Triggers new coverage?           */
      var_behavior,                   /* Variable behavior?               */
      favored,                        /* Currently favored?               */
      fs_redundant;                   /* Marked as redundant in the fs?   */

  u32 bitmap_size,                    /* Number of bits set in bitmap     */
      exec_cksum;                     /* Checksum of the execution trace  */

  u32 exec_us,                        /* Execution time (us)              */
      handicap,                       /* Number of queue cycles behind    */
      depth,                          /* Path depth                       */
      interesting,                    //-interesting /* The number of sub-cases that triggered unique paths and crashs */
      crash,                          //triggered unique  crashs
      path;                           //triggered unique paths
  double probability_len, // Percentage score for seed length.
         probability_rare,
         probability_exec,
         probability_depth,
         probability_interesting;
  u32 distance[20];                   //- distance of seed in this cycle    
  double gaussian[10];                //- gaussian Probability density of seed in this cycle

};

#endif // SEEDSCHEDULE_H



u32 calculate_distance(struct queue* seed,u32 threshold, char distance_typ); 
// u32 max_distance(u32 *threshold);

void update_temp_threshold(struct queue* seed,u32 *temp_threshold);
// void convert_threshold(u32 *temp_threshold,u32 *threshold);
double probability(u32 seedValue, u32 threshold ,u32 max_distance) ; 
u32 distance_seed(u32  seedValue, u32 threshold) ; 
void seed_probability(struct queue* seed,u32 *threshold, u32 cycle_num);


// Update the reference values for this queue entry.
void update_temp_threshold(struct queue* seed, u32 *temp_threshold) {
    
    if (seed != NULL && temp_threshold != NULL) {
        
        //LEN
        if (!temp_threshold[1]) {
            temp_threshold[1] =  seed->len; 
        }else{
            if (seed->len < temp_threshold[1]) 
          
            temp_threshold[1] = seed->len;  
        }
        //RARE
        if (!temp_threshold[2]) {
            temp_threshold[2] =  seed->rare; 
        }else{
            if (seed->rare < temp_threshold[2]) 
            temp_threshold[2] = seed->rare;  
        }
        //EXEC_US
        if (!temp_threshold[13]) {
            temp_threshold[13] =  seed->exec_us; 
        }else{
            if (seed->exec_us < temp_threshold[13]) 
            temp_threshold[13] = seed->exec_us;  
        }
        //depth
        if (!temp_threshold[15]) {
            temp_threshold[15] =  seed->depth; 
        }else{
            if (seed->depth > temp_threshold[14]) 
            temp_threshold[15] = seed->depth;  
        }
        //INTERESTING
        if (!temp_threshold[16]) {
            temp_threshold[16] =  seed->interesting; 
        }else{
            if (seed->interesting > temp_threshold[16]) 
             temp_threshold[16] = seed->interesting;  
        }

    }
}


// Compare the requested attribute with its reference value.
u32 calculate_distance(struct queue* seed, u32 threshold  , char distance_type) {
    
    switch(distance_type) {
        case 'L'://LENGTH
            return abs(seed->len  -  threshold);
        case 'r'://RARE
            return abs(seed->rare  -  threshold);
        case 'E'://EXEC_US
            return abs(seed->exec_us  -  threshold);
        case 'D'://DEPTH
            return abs(seed->depth  -  threshold);
        case 'I'://INTERESTING
            return abs(seed->interesting  -  threshold);
        default:
            return 0;
    }
}


// Compute a percentage score from the distance to the reference.
double probability(u32  seedValue, u32 threshold , u32 max_distance) {
    
    
    u32 distance = distance_seed(seedValue , threshold);
    if(max_distance){
        u32 probability = (1.00 - (1.00 * distance / max_distance))*100 ;
        if(probability>= 95.00){// p >= 95%
            return 0.95*100;
        }else if(probability<=5.00){
            return 0.05*100;
        }else{// 5%<p<95%
            return probability;
        }
    }else{// Use the minimum score when no maximum distance is available.
        return 0.05*100;
    }

    
    
    
    
    
    
    
    
    
    

}

u32 distance_seed(u32  seedValue, u32 threshold) {   // Absolute distance to the reference.
    return abs(seedValue - threshold);
}

























 


void seed_probability(struct queue* seed,u32 *threshold, u32 cycle_num){
    
        
        
        
        
        
        
        
        
        
        
        
        
  
    
}






















//                 best_seed = i;
//                 best_distance = dist;








