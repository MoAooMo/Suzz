#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_SEEDS 10    // 种子总数
#define NUM_ATTRIBUTES 5 // 每个种子的属性数量

typedef struct {
    double attributes[NUM_ATTRIBUTES]; // 种子属性值
    int tested; // 是否被测试过的标记
} Seed;

// 状态空间：所有种子的集合
Seed seeds[NUM_SEEDS];
double threshold[NUM_ATTRIBUTES]; // 动态阈值（每个属性有一个阈值）

// 计算种子与阈值之间的距离（距离函数）
double calculate_distance(Seed seed) {
    double distance = 0;
    for (int i = 0; i < NUM_ATTRIBUTES; i++) {
        distance += fabs(seed.attributes[i] - threshold[i]);
    }
    return distance;
}

// 更新阈值为当前所有种子的最大属性值
void update_threshold() {
    for (int i = 0; i < NUM_ATTRIBUTES; i++) {
        double max_val = 0;
        for (int j = 0; j < NUM_SEEDS; j++) {
            if (seeds[j].attributes[i] > max_val) {
                max_val = seeds[j].attributes[i];
            }
        }
        threshold[i] = max_val; // 更新当前属性的阈值
    }
}

// 奖励机制：如果种子触发新路径，返回正奖励；否则负奖励
double reward(Seed seed, int found_new_path) {
    return found_new_path ? 10.0 : -1.0; // 新路径给予正奖励，未发现则负奖励
}

// ε-greedy 策略：控制探索与利用
int epsilon_greedy(double epsilon) {
    if ((double)rand() / RAND_MAX < epsilon) {
        // 探索：随机选择一个种子
        return rand() % NUM_SEEDS;
    } else {
        // 利用：选择距离阈值最近的种子
        int best_seed = 0;
        double best_distance = calculate_distance(seeds[0]);
        for (int i = 1; i < NUM_SEEDS; i++) {
            double dist = calculate_distance(seeds[i]);
            if (dist < best_distance) {
                best_seed = i;
                best_distance = dist;
            }
        }
        return best_seed;
    }
}

// 执行模糊测试
void fuzz_test(int seed_index) {
    // 假设函数 `found_new_path()` 判断是否发现新路径
    int found_new_path = rand() % 2; // 模拟新路径发现的概率
    double r = reward(seeds[seed_index], found_new_path);
    printf("Tested seed %d, reward: %.2f\n", seed_index, r);

    // 模拟种子的属性值发生变化（种子的自适应变异）
    for (int i = 0; i < NUM_ATTRIBUTES; i++) {
        seeds[seed_index].attributes[i] += (rand() % 10) / 10.0;
    }

    // 更新阈值
    update_threshold();
}

// 初始化种子
void initialize_seeds() {
    for (int i = 0; i < NUM_SEEDS; i++) {
        for (int j = 0; j < NUM_ATTRIBUTES; j++) {
            seeds[i].attributes[j] = rand() % 100 / 10.0;
        }
        seeds[i].tested = 0;
    }
    update_threshold(); // 初始阈值更新
}

int main() {
    srand(time(NULL));
    initialize_seeds();

    double epsilon = 0.2; // 探索率

    for (int i = 0; i < 100; i++) {
        int seed_index = epsilon_greedy(epsilon);
        fuzz_test(seed_index);

        // 模拟 epsilon 随时间减小，增加利用
        epsilon *= 0.99;

        // 模拟长期未发现新路径时增加探索（比如每20轮增加探索）
        if (i % 20 == 0) {
            epsilon = fmin(0.5, epsilon + 0.1); // 探索比例恢复
        }
    }

    return 0;
}

