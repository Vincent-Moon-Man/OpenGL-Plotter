#include <stdio.h>
#include <math.h>

int main() {
    for (int i = 0; i < 360 / 2; i++) {
        printf("%ff, %ff, 0.0f, 1.0f, 0.0f,\n", cos(i), sin(i));
        printf("%ff, %ff, 0.0f, 1.0f, 0.0f,\n", cos(i+1), sin(i+1));
        printf("0.0f, 0.0f, 0.0f, 1.0f, 0.0f,\n");
    }
}