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



u32 calculate_distance(struct queue* seed,u32 threshold, char distance_typ); 
// u32 max_distance(u32 *threshold);

void update_temp_threshold(struct queue* seed,u32 *temp_threshold);
// void convert_threshold(u32 *temp_threshold,u32 *threshold);
double probability(u32 seedValue, u32 threshold ,u32 max_distance) ; 
u32 distance_seed(u32  seedValue, u32 threshold) ; 
void seed_probability(struct queue* seed,u32 *threshold, u32 cycle_num);











 

 

#endif // SEEDSCHEDULE_H

