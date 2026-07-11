#include <stdio.h>
int number_len(int num) {
    int len = 0;
    while (num != 0) {
        num /= 10;
        len += 1;
    }
    return len;
}


int reverse(int result) {
    int new_result = 0;
    int zero_counter = 1;
    while (result % 10 == 0) {
        zero_counter *= 10;
        result /= 10;
    }
    new_result -= result % 10 * zero_counter;
    result /= 10;
    while (result != 0) {
        new_result = (new_result * 10) - (result % 10);
        result /= 10;
    }
    return new_result;
}


int max_num(int num) {
    int result = 0;
    int len = number_len(num);
    int num_of_repet = 0;
    int digit_pos = 0;
    int old_num = num;
    int pos_of_max = 0;
    int max = 0;
    if (num < 0) {
        num *= -1;
    }
    for (num_of_repet; num_of_repet != len; num_of_repet ++) {
        digit_pos = 1;
        max = -1;
        while (num / digit_pos != 0) {
            if ((num / digit_pos) % 10 > max) {
                max = (num / digit_pos) % 10;
                pos_of_max = digit_pos * 10;
            }
            digit_pos *= 10;
        }
        result *= 10;
        if (max != -1) {
            result += max;
        }
        num = (num - num % pos_of_max) / 10 + (num % (pos_of_max / 10));
    }
    if (old_num < 0) {
        return reverse(result);
    }
    else {
        return result;
    }
}


int main() {
    int num = 0;
    printf("Введите целое число: ");
    if (scanf("%d", &num) == 0) {
        printf("Ошибка. Введите целое число!\n");
        return 1;
    }
    else {
        int out = max_num(num);
        printf("Максимальное число, которое можно составить из цифр введённого числа: %d\n", out);
        return 0;
    }
}