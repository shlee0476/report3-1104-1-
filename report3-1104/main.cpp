#include <stdio.h>
#include <stdlib.h> // rand(), srand() 함수 사용을 위해
#include <time.h>   // time() 함수 사용을 위해
#include <math.h>   // sqrt() 함수 사용을 위해

#define ARRAY_SIZE 10 // 배열 크기 (10개)
#define MIN_RANGE 1   // 무작위 생성 최소 범위
#define MAX_RANGE 100 // 무작위 생성 최대 범위

// ------------------- 함수 선언 -------------------
// 1. 배열에 무작위 정수를 채우는 함수 (선택문 사용 포함)
void generate_random_numbers(int arr[], int size, int min, int max);

// 2. 배열 요소의 총합을 계산하는 함수 (반복문 사용)
int calculate_sum(int arr[], int size);

// 3. 분산과 표준편차를 계산하고 출력하는 함수
void calculate_statistics(int arr[], int size, int total_sum);
// -----------------------------------------------

int main() {
    int numbers[ARRAY_SIZE];
    int total_sum;

    // 난수 생성기 초기화 (time(NULL)은 매번 다른 시드 값을 제공)
    srand(time(NULL));

    // 1. 무작위 정수 생성 및 출력
    generate_random_numbers(numbers, ARRAY_SIZE, MIN_RANGE, MAX_RANGE);

    printf("--- 10개의 무작위 정수 생성 (%d ~ %d) ---\n", MIN_RANGE, MAX_RANGE);
    // 배열의 내용을 출력하기 위한 반복문
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n\n");

    // 2. 총합 계산
    total_sum = calculate_sum(numbers, ARRAY_SIZE);

    // 3. 통계 계산 (분산, 표준편차)
    calculate_statistics(numbers, ARRAY_SIZE, total_sum);

    return 0;
}

// ------------------- 함수 정의 -------------------

// 1. 배열에 무작위 정수를 채우는 함수
void generate_random_numbers(int arr[], int size, int min, int max) {
    for (int i = 0; i < size; i++) {
        // rand() % (max - min + 1) + min : [min, max] 범위의 난수 생성 공식
        arr[i] = (rand() % (max - min + 1)) + min;

        // **선택문 사용 예시**: 생성된 숫자가 50 초과인지 확인하여 출력 (디버깅 목적)
        if (arr[i] > 50) {
            // 주석 처리: 실제 실행 시 출력하지 않음
            // printf("DEBUG: %d is large.\n", arr[i]); 
        }
        else {
            // printf("DEBUG: %d is small/mid.\n", arr[i]);
        }
    }
}

// 2. 배열 요소의 총합을 계산하는 함수
int calculate_sum(int arr[], int size) {
    int sum = 0;
    // **반복문 (for) 사용**: 배열의 모든 요소를 순회하며 총합을 계산
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// 3. 분산과 표준편차를 계산하고 출력하는 함수
void calculate_statistics(int arr[], int size, int total_sum) {
    double average = (double)total_sum / size; // 평균
    double sum_of_squared_differences = 0.0; // 편차 제곱의 합
    double variance; // 분산
    double standard_deviation; // 표준편차

    printf("총합: %d\n", total_sum);
    printf("평균: %.2f\n", average);

    // **반복문 (for) 사용**: 모든 요소에 대해 편차의 제곱을 구하여 합산
    for (int i = 0; i < size; i++) {
        double difference = arr[i] - average; // 편차 (x_i - mean)
        sum_of_squared_differences += difference * difference; // 편차 제곱의 합 시그마(x_i - mean)^2
    }

    // 분산 계산 (편차 제곱의 합 / N)
    variance = sum_of_squared_differences / size;
    // 표준편차 계산 (분산의 제곱근)
    standard_deviation = sqrt(variance);

    printf("분산: %.2f\n", variance);
    printf("표준편차: %.2f\n", standard_deviation);
}